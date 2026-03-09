# micro-db

A key-value store database built from scratch in C.

Learning project: understanding how databases work under the hood — from hash tables to disk persistence to networking.

## Quick Start

```bash
make        # build
make run    # build and run
make clean  # remove compiled files
```

## Usage

```
micro-db> SET name Noam
OK
micro-db> GET name
Noam
micro-db> DEL name
OK (deleted)
micro-db> DUMP
=== micro-db dump (0 entries) ===
==================================
micro-db> QUIT
Bye!
```

## Roadmap

- [x] Phase 1: In-memory hash table + REPL
- [ ] Phase 2: Persistence (write-ahead log)
- [ ] Phase 3: Storage engine (B-tree / LSM-tree)
- [ ] Phase 4: Query layer
- [ ] Phase 5: Networking (TCP server + client)
- [ ] Phase 6: Production hardening

## License

MIT
