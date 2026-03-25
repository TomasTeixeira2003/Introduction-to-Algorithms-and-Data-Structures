# Flight Management System 

A command-line application written in **C** that simulates a flight management system between airports.

## Overview
This project allows the creation and management of airports and flights, supporting queries and time progression through a command-based interface.

The system reads commands from standard input and prints results to standard output, following strict formatting rules.

---

## Features
- Add and list airports  
- Create and list flights  
- Query flights by departure or arrival  
- Simulate system date progression  
- Input validation and error handling  

---

##  Usage
| Command | Syntax                                                     | Description                            |
| ------- | ---------------------------------------------------------- | -------------------------------------- |
| `a`     | `a <ID> <country> <city>`                                  | Add a new airport                      |
| `l`     | `l [<ID> <ID> ...]`                                        | List all airports or specific ones     |
| `v`     | `v <code> <dep> <arr> <date> <time> <duration> <capacity>` | Add a new flight                       |
| `v`     | `v`                                                        | List all flights                       |
| `p`     | `p <ID>`                                                   | List flights departing from an airport |
| `c`     | `c <ID>`                                                   | List flights arriving at an airport    |
| `t`     | `t <date>`                                                 | Advance system date                    |
| `q`     | `q`                                                        | Quit the program                       |

### Compile
```bash
gcc -Wall -Wextra -Werror -ansi -pedantic -o proj1 *.c
