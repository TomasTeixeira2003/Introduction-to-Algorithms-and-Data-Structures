# Flight Management System — Part 2

Extension of the flight management system developed in Part 1, adding support for **reservations and deletion operations**, with dynamic memory management.

## Overview
This project extends the original system by introducing reservation handling and improved data management. The program continues to use a command-based interface via standard input/output.

---

## Features
- Airport and flight management  
- Flight creation and queries  
- Reservation system per flight  
- Deletion of flights and reservations  
- System date control  
- Error handling and memory management  

---

## Usage
| Command | Syntax                                                     | Description                    |
| ------- | ---------------------------------------------------------- | ------------------------------ |
| `a`     | `a <ID> <country> <city>`                                  | Add a new airport              |
| `l`     | `l [<ID> <ID> ...]`                                        | List airports                  |
| `v`     | `v <code> <dep> <arr> <date> <time> <duration> <capacity>` | Add a flight                   |
| `v`     | `v`                                                        | List all flights               |
| `p`     | `p <ID>`                                                   | List flights by departure      |
| `c`     | `c <ID>`                                                   | List flights by arrival        |
| `t`     | `t <date>`                                                 | Advance system date            |
| `r`     | `r <flightCode> <date> <resCode> <passengers>`             | Add a reservation              |
| `r`     | `r <flightCode> <date>`                                    | List reservations for a flight |
| `e`     | `e <code>`                                                 | Delete a flight or reservation |
| `q`     | `q`                                                        | Quit program                   |

### Compile
```bash
gcc -Wall -Wextra -Werror -ansi -pedantic -o proj2 *.c
