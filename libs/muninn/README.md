# muninn

An asynchronous logger for C++23, named after Odin's raven of memory.

## Design

Log calls format on the calling thread and write a record into an mmap'd ring, which is both the
queue and a write-ahead log. One writer thread drains it into the log files. Log calls are
`noexcept`; startup errors throw `muninn::LoggerError`.

## Use

```cmake
add_subdirectory(libs/muninn)
target_link_libraries(app PRIVATE muninn::muninn)
```

```cpp
#include "muninn/logger.hpp"

const muninn::LogConfig config = muninn::Init("app.wal");
muninn::Logger log("main", "main.log", config);
log.Info("started");
```
