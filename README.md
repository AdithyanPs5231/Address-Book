# Address Book in C

A simple command-line address book written in C. Contacts are stored in a CSV file, so they persist between runs.

## Features

- **Add** a contact (name, phone number, email) with input validation and duplicate checks
- **Search** by name, phone number, or email (case-insensitive, partial matches supported)
- **Edit** the name, phone number, or email of an existing contact
- **Delete** a contact
- **List** all saved contacts
- **Persistent storage** in `database.csv`, loaded at startup and saved on exit

## Project Structure

```
.
├── main.c           # Entry point and main menu loop
├── addressbook.c    # Contact operations, validation, file I/O
├── addressbook.h    # Structs and function declarations
├── database.csv     # Contact storage (name,phone,email per line)
├── Makefile
└── README.md
```

## Requirements

- GCC (or any C compiler with `strcasestr` support, a GNU extension)
- Linux, macOS, or WSL on Windows

## Build and Run

```bash
git clone https://github.com/<your-username>/<repo-name>.git
cd <repo-name>
make
./addressbook
```

Or compile manually:

```bash
gcc -D_GNU_SOURCE -Wall -o addressbook main.c addressbook.c
./addressbook
```

> `database.csv` must exist in the working directory before the first run. If it doesn't, create an empty one with `touch database.csv`.

## Usage

```
Address Book Menu:
1. Add/Create contact
2. Search contact
3. Edit contact
4. Delete contact
5. List all contacts
6. Exit
Enter your choice:
```

Choose an option by typing its number. **Option 6 saves all changes to `database.csv` and exits**, so always quit through the menu rather than closing the terminal.

### Searching, editing, and deleting

Edit and delete first run a search. Search results are numbered; enter the number of the contact you want to act on.

### Input rules

| Field | Rule |
|-------|------|
| Name | Must be unique. Single word only (no spaces). |
| Phone | Exactly 10 characters, first digit 6-9, must be unique. |
| Email | Must end in `.com`, must not start with `@` or have `@` directly before `.com`, must be unique. Converted to lowercase on save. |

## Data Format

`database.csv` stores one contact per line:

```
name,phone,email
```

Example:

```
alice,9876543210,alice@example.com
bob,8123456789,bob@example.com
```

## Limitations and Planned Improvements

This is a learning project, and there are known areas to improve:

- [ ] Maximum of 100 contacts, with no bounds check when adding
- [ ] Names cannot contain spaces (input uses `scanf("%s")`)
- [ ] Phone validation only reliably checks length and first digit; non-digit characters are not rejected
- [ ] Edit does not re-run validation or duplicate checks
- [ ] Program crashes if `database.csv` is missing
- [ ] Search and edit/delete do not validate the selected contact number
- [ ] Search input is limited to 19 characters

Contributions and suggestions are welcome.

## Contributing

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/my-feature`)
3. Commit your changes (`git commit -m "Add my feature"`)
4. Push to the branch (`git push origin feature/my-feature`)
5. Open a Pull Request

## License

Distributed under the MIT License. See `LICENSE` for details.
