# Basic HTTP Server in C

## Overview
This project is a lightweight HTTP/1.1 server implemented in C, designed to demonstrate a strong understanding of low-level networking concepts. It was built as part of a Network Systems course and focuses on how web communication works beneath modern frameworks.

Rather than relying on libraries or existing servers, this project manually implements TCP socket handling and HTTP request/response parsing to clearly demonstrate protocol-level knowledge.

---

## Why This Project Matters
Most web applications abstract networking details behind frameworks. This project intentionally avoids that abstraction to show:

- How TCP connections are created and managed
- How HTTP requests are parsed at the byte level
- How servers construct valid HTTP responses
- How the client–server model works in practice

This makes the project especially relevant for systems, backend, and infrastructure-focused roles.

---

## Features
- TCP socket creation, binding, and listening
- Accepts incoming client connections
- Parses basic HTTP GET requests
- Serves static files from the local directory
- Returns correct HTTP status codes:
  - 200 OK
  - 404 Not Found
- Clean connection teardown after response

---

## Tech Stack
- Language: C
- Networking: Berkeley sockets (TCP)
- Protocol: HTTP/1.1
- Platform: Linux / Unix-based systems

---

## Project Structure
```
Basic-HTTP-Server/
│
├── server-1.c     # Core HTTP server implementation
└── README.md      # Project documentation
```

---

## Build and Run

### Compile
```
gcc server-1.c -o server
```

### Run
```
./server
```

Once running, open a browser and visit:
```
http://localhost:<PORT>
```
Replace `<PORT>` with the port number defined in the source code.

---

## Key Learnings
- Implemented TCP socket communication from scratch
- Gained hands-on experience with HTTP request/response formats
- Improved understanding of networking at the application layer
- Learned the difference between writing working code and fully understanding networking concepts

---

## Limitations
- Single-client handling (no concurrency)
- GET requests only
- No HTTPS or advanced HTTP features

These constraints were intentional to keep the focus on fundamentals.

---

## Summary
This project demonstrates practical systems-level programming skills and a solid understanding of how web servers operate internally. It serves as a strong foundation for more advanced networking, backend, or distributed systems work.
