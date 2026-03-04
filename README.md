*This project has been created as part of the 42 curriculum by jmafueni, asoumare and ijabir.*

# ft_irc

## Description

**ft_irc** is a custom implementation of an IRC (Internet Relay Chat) server written in C++.  
The goal of this project is to recreate the core behavior of a real IRC server, following the RFC 1459 specification, while handling multiple clients simultaneously and managing communication between them.

The server supports standard IRC features such as:
- User registration (PASS, NICK, USER)
- Private messaging (PRIVMSG)
- Channel management (JOIN, PART, KICK, INVITE, TOPIC)
- Operator privileges
- Channel modes
- Multiple client handling using non-blocking I/O

The project focuses heavily on:
- Socket programming
- Event-driven architecture
- Memory safety
- Clean command parsing
- Robust error handling

### Bonus – File Transfer

The bonus part implements a basic file transfer mechanism inspired by DCC (Direct Client-to-Client).  
This allows users to send files directly to each other through the IRC server negotiation phase.

The implementation includes:
- File transfer request negotiation
- Direct client connection handling
- Chunk-based file transmission
- Error and interruption management

The goal of this bonus was to extend IRC functionality beyond messaging and explore peer-to-peer communication.

## Bot Integration

As an additional feature, the server includes a simple IRC bot designed to interact with users inside channels.

### Purpose

The bot was implemented to explore automated command handling and server-side message generation.  
It connects like a normal IRC client but is managed internally by the server.

### Features

The bot can:

- Respond to specific commands (e.g., `joke`, `time`, etc.)
- Interact inside channels
- Automatically react to certain keywords
- Remain active even if no users are connected

The goal was not to create a complex AI chatbot, but rather to demonstrate:

- Automated command parsing
- Event-triggered responses
- Clean integration with the existing command dispatch system

### Technical Implementation

The bot is treated internally as a special client instance:

- It has a nickname and user structure
- It listens to channel messages
- It responds through the same message broadcasting system as regular users

This approach ensures:
- No duplicated messaging logic
- Clean integration with the server architecture
- Full compatibility with channel permissions

The bot does not bypass IRC rules and respects channel modes and permissions.

---

## Extended Features Summary

With both bonus parts implemented, the server now supports:

- Real-time messaging
- Channel management
- Operator privileges
- File transfer between users
- Automated bot interaction
---

## Features

- Multiple clients handled simultaneously
- Non-blocking sockets using `select()`
- Robust command parsing system
- Channel operator system
- Private and channel messaging
- Proper disconnection handling
- File transfer (bonus)
- Memory-leak free (tested with AddressSanitizer)

---

## Technical Overview

- Language: **C++ (C++98 standard)**
- Networking: BSD sockets
- Multiplexing: `select()`
- Architecture: Event loop driven server
- No external libraries used

The server follows a modular architecture:
- Server core (connection management)
- Client class (state management)
- Channel class (channel logic)
- Command parsing and dispatch system

Special attention was given to:
- Avoiding undefined behavior
- Preventing use-after-free errors
- Keeping parsing independent from execution logic

---

## Instructions

### Compilation

```bash
make