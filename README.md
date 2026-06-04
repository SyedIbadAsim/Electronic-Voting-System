# Electronic Voting System

## Overview

A secure Electronic Voting System developed in C++ that enables voter registration, candidate management, vote casting, result generation, and email-based credential delivery.

The project focuses on improving election transparency and preventing duplicate voting through voter authentication and vote tracking mechanisms.

## Features

### Voter Management
- Add new voters
- Delete registered voters
- Store voter records
- Prevent duplicate registrations

### Authentication
- NIC-based voter identification
- Password generation for voters
- Password hashing using C++ hashing functions
- Validation before voting

### Voting System
- One-person one-vote mechanism
- Candidate selection
- Vote recording
- Duplicate vote prevention

### Candidate Management
- Add candidates
- View candidate list
- Count votes automatically

### Result Management
- Store election results
- Generate final vote counts
- Display election outcomes

### Email Integration
- Automatic credential delivery via SMTP
- Email notifications using cURL/libcurl

## Tech Stack

- C++
- STL (Vectors, Algorithms, File Handling)
- SMTP Email Services
- libcurl
- File-based Storage

## Project Structure

- `main.cpp` – Core application logic
- `libcurl-x64.dll` – SMTP email functionality
- `Makefile.win` – Build configuration
- Project files for Dev-C++

## Security Features

- Password hashing
- Vote tracking
- Authentication checks
- Prevention of multiple votes

## How the System Works

1. Administrator enters admin keyword.
2. Admin can:
   - Add voters
   - Delete voters
   - Add candidates
   - View candidates
   - View results

3. When a voter is added:
   - A random password is generated.
   - Password is hashed and stored.
   - Credentials are emailed to the voter.

4. Voters authenticate using:
   - NIC
   - Password

5. Vote is recorded and voter status is updated.

6. Results are stored and displayed.

## Learning Outcomes

- Object-Oriented Programming
- Authentication Systems
- SMTP Email Integration
- Secure Credential Handling
- File Management in C++
- Election System Design

## Future Improvements

- Database integration (MySQL/PostgreSQL)
- Web-based voting portal
- Two-factor authentication
- Encrypted storage
- Admin dashboard
- Real-time election analytics

## Authors

Cyber Security / Programming 3rd Semester Project
Electronic Voting System
