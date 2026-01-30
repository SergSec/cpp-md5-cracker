A high-performance MD5 wordlist cracker developed in C++ using the **OpenSSL** API.


## Purpose

In penetration testing environments, it is often necessary to compile custom tools to bypass environment restrictions or maximize performance on resource-limited machines. This project demonstrates:

1.  Implementation of native cryptographic libraries in C++.

2.  Efficient memory management for processing large wordlists (e.g., `rockyou.txt`).

3.  Real-time performance metrics (Hashes per second).


## Performance

In lab tests (Kali Linux), this tool achieved:

* **~1,050,000 hashes/sec** (Single-threaded).

* Full processing of `rockyou.txt` (14.3M lines) in under 14 seconds.


## Installation & Compilation


### Prerequisites

You need the OpenSSL development libraries and the build-essential package:

```bash
sudo apt update && sudo apt install libssl-dev build-essential -y
 ```

## Compilation

```bash
g++ cracker.cpp -o cracker -lssl -lcrypto
 ```


### Usage

```bash
./cracker <TARGET_MD5_HASH> <PATH_TO_WORDLIST>
 ```
