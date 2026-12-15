# Voting Management System

A simple C-based voting application developed using GTK and SQLite. Users can select a candidate, record a vote and view the total votes for each candidate.

## Features

- Simple graphical interface
- Vote for one of the listed candidates
- Save votes in an SQLite database
- View vote counts for each candidate
- Keep votes saved after closing the application

## Technologies Used

- C
- GTK 3
- SQLite

## Project Structure

```text
VotingManagementSystem/
├── src/
│   └── voting_system.c
├── README.md
└── .gitignore
```

## Requirements

- C compiler (such as GCC)
- GTK 3 development files
- SQLite development files

## Run on Linux

Install the required packages (Ubuntu/Debian):

```bash
sudo apt update
sudo apt install build-essential libgtk-3-dev libsqlite3-dev pkg-config
```

Compile the program from the main project folder:

```bash
gcc src/voting_system.c -o voting_system $(pkg-config --cflags --libs gtk+-3.0 sqlite3)
```

Run it:

```bash
./voting_system
```

The program creates `voting.db` automatically in the folder from which it is run.

## How to Use

1. Open the application.
2. Click the button for the candidate you want to vote for.
3. A message confirms that the vote was recorded.
4. Click **Show Results** to see the vote count for each candidate.
5. Close and reopen the application; saved votes remain in the database.

## Database

The application creates one table called `votes`.

| Column | Purpose |
|---|---|
| id | Unique vote record number |
| candidate | Candidate selected |

## Limitations

- This is a basic academic demonstration.
- It does not have voter login or duplicate-vote prevention.
- Anyone using the application can cast multiple votes.
- It is not suitable for real elections or official voting.

## Future Improvements

- Add voter registration.
- Prevent duplicate voting.
- Add an administrator login.
- Display results using a chart.

## Author

Add your name and details here.
