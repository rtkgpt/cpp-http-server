# Simple C++ HTTP Server

A lightweight HTTP server built in **C++** using sockets.  
This project was created on **WSL (Windows Subsystem for Linux)** as part of my journey learning C++ and data structures, before transitioning to Java for backend development.

---

## 🚀 Features
- **[Serve HTML files](ca://s?q=Serve_HTML_in_CPP_server)** from a `public/` directory
- **[Basic routing](ca://s?q=Add_routing_to_CPP_server)** for `/`, `/about`, and `/contact`
- **[Logging](ca://s?q=Add_logging_to_CPP_server)** of incoming requests and responses
- **[Error handling](ca://s?q=Handle_404_in_CPP_server)** with a simple 404 page

---

## 📂 Project Structure
cpp-http-server/
├── src/
│   ├── main.cpp
│   ├── server.cpp
│   └── server.h
├── public/
│   ├── index.html
│   ├── about.html
│   └── contact.html
└── Makefile
