# ratatosk

Networking for the Postgres wire protocol, named after the squirrel that carries messages up and
down the world tree.

## Layout

- `server/`: accepts connections from applications.
- `client/`: connects to Postgres.
- `include/ratatosk/`: the public API. Server and client headers are private to the library.

## Use

```cmake
add_subdirectory(libs/muninn)    # ratatosk logs through muninn
add_subdirectory(libs/ratatosk)
target_link_libraries(app PRIVATE ratatosk::ratatosk)
```
