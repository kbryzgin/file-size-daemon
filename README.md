# File Size Daemon

A C daemon that reports the current size of a specified file via a UNIX domain socket.

## Build

```bash
make
```

## Run

Foreground mode:

```bash
./file-size-daemon -s /tmp/test.sock -f tests/test_file.txt
```

Background mode:

```bash
./file-size-daemon -s /tmp/test.sock -f tests/test_file.txt -d
```

## Connect

```bash
ncat --recv-only -U /tmp/test.sock
```

The server returns the file size in bytes or `ERROR` if the file size cannot be obtained.

## Tests

```bash
make test
```

## Clean

```bash
make clean
```
