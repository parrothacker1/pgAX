# pgAX

Accelerator for Postgres, like DAX.

A wire-protocol multiplexer in front of Postgres that caches **intermediate results**.

## The idea

- Many queries share one expensive piece (a join or aggregate over X). pgAX materializes that
  piece once, runs the part it can on its own engine, and hands the result to Postgres to finish.
- When nothing else is left to compute, it serves the materialized result directly.
- Candidates are ranked by **hits × computation cost**.
- Invalidation follows the **WAL stream**: a change to a table evicts the results that depend on it.
  A TTL is only the fallback.

**Status:** research and baseline benchmarks only (2026-12-23). No product code yet.

## What already exists

ReadySet already supports Postgres, so "ReadySet for Postgres" is not the difference. The open
space is **reusing one intermediate across different queries**.

| Product | What it caches | How it invalidates | Licence |
|---|---|---|---|
| [ReadySet](https://github.com/readysettech/readyset) | Query shapes. Deep: maintained dataflow. Shallow (the default): TTL | Logical replication (deep) | BSL 1.1 |
| [PgCache](https://github.com/PgCache/pgcache) | Rows and some materialized results, in its own Postgres | Logical replication, updates in place or invalidates | Elastic 2.0 |
| [Pgpool-II](https://pgpool.net/) | Whole results | Table-level, only for writes sent through it | BSD-style |
| [ProxySQL](https://proxysql.com/documentation/query-cache) | Whole results | TTL only | GPL-3.0 |
| [PgBouncer](https://github.com/pgbouncer/pgbouncer) | Nothing (pooler) | n/a | ISC |
| [pg_ivm](https://github.com/sraoss/pg_ivm) | Materialized view inside Postgres | Triggers, incremental | PostgreSQL |

Not benchmarked: [Materialize](https://github.com/MaterializeInc/materialize) and
[RisingWave](https://github.com/risingwavelabs/risingwave) (streaming databases that maintain
views you define), Epsio (closed source), [Noria](https://github.com/mit-pdos/noria) (research
prototype behind ReadySet's design, last pushed 2021).

Prior art for the ranking idea:

- [Recycling intermediates](https://homepages.cwi.nl/~boncz/msc/2010-FabianNagel.pdf) (MonetDB,
  Vectorwise): decides which intermediates to admit and evict in a limited cache.
- [CloudViews](https://www.microsoft.com/en-us/research/publication/production-experiences-from-computation-reuse-at-microsoft/)
  (Microsoft): automatic reuse of shared subexpressions; reports 34% lower cumulative job latency.
- [Redshift automated materialized views](https://docs.aws.amazon.com/redshift/latest/dg/materialized-view-auto-mv.html):
  creates views from the observed workload, weighing benefit against maintenance cost.

## Benchmarks

### Setup

- i7-1255U laptop, one host, Docker. Postgres 17.12 on 2 performance cores (4 threads, 5 GB).
  The system under test on 4 efficiency cores (4 GB). Load client on 4 other efficiency cores.
- One system at a time, fresh database each time. Median of 3 runs of 15 s, prepared statements,
  12 clients unless noted.
- Data: 3M order items, 1M orders, 100k customers, 1k products (334 MB).
- Versions: PgBouncer 1.26.2, Pgpool-II 4.7.4, ProxySQL 3.1.14, ReadySet stable-261217,
  PgCache 0.9.5, pg_ivm 1.17.
- Raw results are in [results/](results/), one JSON record per line (`check-*` are the follow-up runs,
  `mv` is the rollup ceiling). The harness is not part of this repository.

### Workloads

- **Lookup:** one customer by primary key, random id.
- **Repeat:** one expensive join + aggregate, identical every time.
- **Family:** four *different* queries sharing the `order_items ⋈ orders` join, random parameters.
  This is the case pgAX is for.
- **Rollup ceiling:** the Family queries rewritten by hand against a `(day, product)` table inside
  Postgres. No proxy. It shows what reusing the intermediate could give.

### Throughput (queries/s)

| System | Lookup | Lookup, 200 clients | Repeat | Family |
|---|---|---|---|---|
| Postgres direct | 193,826 | 94,557 | 3.1 | 6.3 |
| Rollup ceiling | – | – | 25.9 | **183** |
| PgBouncer | 56,493 | 44,607 | 3.1 | 6.7 |
| Pgpool-II | 33,603 | 24,147 | 32,140 | 7.8 |
| ProxySQL | 127,035 | 112,021 | 76,322 | 5.7 |
| ReadySet | 156,775 | 143,014 | **84,064** | 7.0 |
| PgCache | 26,874 | 3,982 | 3,272 | 2.6 |

p99 latency: Repeat is 0.25 ms on ReadySet and 6.3 s direct. Family is 5 s direct and 148 ms on
the rollup.

Lookup is not a like-for-like proxy overhead figure. Postgres runs on the faster cores. PgBouncer
passes every lookup through and is single-threaded, so its figure is about one core's worth.
Pgpool-II, ProxySQL, ReadySet and PgCache answer mostly from cache.
The rollup table was static: it was not maintained or tested under writes.

### Writes while reading

The Repeat query, with inserts into a table it reads.

| System | No writes | 1 write/s | 50 writes/s | What keeps it fresh |
|---|---|---|---|---|
| ReadySet (deep cache) | 89,037 | 85,593 | **83,660** | WAL, maintains the result |
| Pgpool-II | 33,659 | 5,352 | 162 | table eviction |
| PgCache | 5,792 | 1.8 | 1.8 | WAL |

A second run used a query shape with 50 parameter values:

| System | No writes | 1 write/s | 50 writes/s | What keeps it fresh |
|---|---|---|---|---|
| Postgres direct | 7.0 | 7.0 | 6.9 | n/a |
| Pgpool-II | 24,796 | 8.0 | 7.0 | table eviction |
| PgCache | 18.6 | 1.8 | 1.6 | WAL |
| ProxySQL | 12.6 | 11.2 | 12.1 | **nothing** (5 s TTL, serves stale) |
| ReadySet | 1,915 | 2,937 | 66 | **nothing** (no deep cache, 10 s TTL, serves stale) |

ReadySet's figures in the second table are noisy and not explained.

### How soon a committed write is visible

A one-row primary-key read, checked to be served from cache.

| System | Write through the proxy | Write straight to Postgres |
|---|---|---|
| PgBouncer (no cache) | 1.9 ms | 1.9 ms |
| Pgpool-II | 3.4 ms | **never** (10 of 10 still stale after 8 s) |
| ProxySQL | 4.8 s | 4.8 s |
| ReadySet (deep cache) | 3.7 ms | 3.8 ms |
| PgCache | not cached | not cached |

### Cost of sending a cached intermediate back to Postgres

This is the core pgAX mechanism. Postgres finishes a join + group-by over an intermediate of N
rows; one client, median latency. The payload is prepared before the timer starts. Without any
cache, the plain query takes about **650 ms**.

| Intermediate rows | Array parameters | Temp table + `COPY` | Inlined `VALUES` | Already a table in Postgres |
|---|---|---|---|---|
| 1,000 | 2.1 ms | 8.2 ms | 1.5 ms | 1.1 ms |
| 52,980 | 20 ms | 22 ms | 54 ms | 10 ms |
| 364,866 | 136 ms | 121 ms | 414 ms | 42 ms |

Keeping the `(day, product)` rollup fresh with pg_ivm raised a single-row insert from 3.27 ms to
3.49 ms. That timing includes the commit, which likely hides much of the relative cost, and only
one writer was tested.

## The bar to clear

| Area | Target | Set by |
|---|---|---|
| Different queries sharing a join | well above 7.8 QPS, toward 183 | Pgpool-II / rollup ceiling |
| Exact repeat served from cache | 84k QPS, p99 under 0.25 ms | ReadySet |
| Point lookups passing through | 56k QPS or more | PgBouncer (one core) |
| Staleness, including direct writes | under 4 ms | ReadySet |
| Exact repeat under 50 writes/s | 84k QPS with no TTL | ReadySet (deep cache) |

## What this means for the design

1. **The niche is reuse across different queries.** No proxy tested got past 8 QPS on the Family
   workload. Freshness under writes for a repeated query is already solved by ReadySet, for the
   queries it can deep cache.
2. **Shipping intermediates pays off, even large ones.** 365k rows costs about 130 ms against 650 ms
   uncached. It is still 3× slower than a table inside Postgres, so for big intermediates consider
   materializing into Postgres and rewriting the query. Use arrays or `COPY`, not inlined `VALUES`.
3. **Eviction alone will not survive writes.** At one write per second, table eviction cut Pgpool-II
   from 24,796 to 8 QPS on 50 cached variants. ReadySet, which maintains results, barely moved.
   Plan for incremental maintenance for hot intermediates.
4. **Rank by more than hits × cost.** Divide by the size of the result and subtract what it costs
   to keep fresh; age old hits out.
5. **Risks to handle early:**
   - Read-your-writes: the WAL stream lags the commit by a few milliseconds.
   - Logical replication does not carry DDL (PgCache uses event triggers for this).
   - An unconsumed replication slot makes Postgres retain WAL until the disk fills.
   - Volatile functions, views, row-level security and session settings can change a result
     without a matching table change.

## Caveats

- One host, so network round trips are nearly free. The Postgres CPU is small (4 threads).
- ReadySet rejected deep caching for all four Family queries ("straddled joins are not supported").
  With its experimental flag they were accepted but mostly timed out to Postgres, so it was left off.
  Its mixed-comparison and post-lookup experimental flags were on.
- PgCache and ReadySet are tunable; these are near-default settings.
- Not benchmarked: Redis cache-aside, PgDog, PgCat.
