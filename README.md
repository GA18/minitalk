*This project was created as part of the 42 curriculum by g-alves-.*

---

# Description

The **Minitalk** is a project that implements a **mini inter-process communication protocol** on Linux using signals (`SIGUSR1` and `SIGUSR2`). The goal is to allow a client process to send text messages to a server process in a **reliable and synchronous** manner, simulating network protocol concepts like **TCP**, including flow control and ACK.

The project consists of:

**Client:** sends each character of the message bit by bit to the server, waiting for confirmation before continuing.

**Server:** receives the signals, reconstructs the characters, and prints the message to the terminal, sending an ACK for each received byte.

---

# Instructions

## Compilation
Use o `` make `` to compile the client and server binaries. Example:

```
make
```

Execution

Server:

```
./server
```

The program will display the server's PID, which is required for the client.

Client:

```
./client <SERVER_PID> "message to send"
```

The client will send the message to the server, which will print the content to the terminal.

---

# Resources

## Documentation
- Unix signals documentation: signal(7) Linux Manual
- Tutorial on sigaction: The Linux Programming Interface
- Concepts of reliable protocols and TCP: networking books and articles, e.g., *Computer Networking: A Top-Down Approach*

## AI Used For:

- Code explanation and construction of educational examples.
- Explanation of the correlation between Minitalk and communication protocols, such as TCP.

Usage Examples

Start the server:

```
$ ./server
Server PID: 12345
```

Send a message via the client:

```
$ ./client 12345 "Hello, Minitalk!"
```

Server output:
```
Hello, Minitalk!
```

Technical Choices

- Synchronous communication using signals to ensure reliability.
- Reconstruction of bytes from received bits, simulating data transmission like in network protocols.
- Use of sigaction to capture signals with sender process information (siginfo_t).

Notes

- The project works only on Unix/Linux systems.
- The client depends on the correct server PID and does not work across different machines.
- For future optimizations, it is possible to implement multi-byte buffers and cumulative ACKs, reducing the number of signals sent.

