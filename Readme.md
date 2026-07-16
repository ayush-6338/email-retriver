This is the work flow

Your C++ Program
        ↓
     IMAP
        ↓
Mail Server (Gmail)
        ↓
Your Inbox

What you do need

You need access to:

Your email address
Authentication credentials (usually an App Password for Gmail)
The IMAP server address

For Gmail:

Server: imap.gmail.com
Port: 993
Protocol: IMAP over SSL

Your program sends commands like:

LOGIN
SELECT INBOX
SEARCH UNSEEN
FETCH

The server replies with email data.

Think of it like this

A browser isn't required to access a website.

Browser
    ↓
HTTP
    ↓
Website Server

You could write your own HTTP client in C++ and talk to the server directly.

Email works the same way:

Mail Client
      ↓
    IMAP
      ↓
Mail Server

You can write your own IMAP client and talk to the mail server directly.


EmailNotifier/
│
├── CMakeLists.txt              // Build configuration
├── README.md
├── .gitignore
│
├── config/
│   └── config.ini              // Email, server, port
│
├── include/
│   ├── EmailClient.h
│   ├── IMAPConnection.h
│   ├── ConfigManager.h
│   ├── EmailParser.h
│   ├── Logger.h
│   └── Utils.h
│
├── src/
│   ├── main.cpp
│   ├── EmailClient.cpp
│   ├── IMAPConnection.cpp
│   ├── ConfigManager.cpp
│   ├── EmailParser.cpp
│   ├── Logger.cpp
│   └── Utils.cpp
│
├── models/
│   └── Email.h
│
├── logs/
│   └── app.log
│
├── cache/
│   └── last_uid.txt
│
├── third_party/
│   └── (libcurl/OpenSSL if needed)
│
└── build/