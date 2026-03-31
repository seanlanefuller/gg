# GiGi (gg) - AI Assistant

GiGi (gg) is a simple, rule-based AI program. You can ask it questions, train it with new data, and perform basic calculations.

## Features

- **Rule-Based Responses**: Answers questions based on a set of rules.
- **Dynamic Training**: Capable of learning from question/response pairs.
- **Variable Support**: Uses special variables (like `*` for wildcards and `$1`, `$2`, etc. for responses) to handle dynamic input.
- **Built-in Functions**:
  - `$a`: Static value ("apple")
  - `$b`: Static value ("banana")
  - `$m`: Runs `make` in the current directory
  - `$n`: Returns "GiGi"
  - `$t`: Returns the current date and time
- **Calculation Mode**: Performs simple math using the `=` command.
- **Search Integration**: Automatically searches Google if it can't find a response in its rules.

## Getting Started

### Prerequisites

- A C++ compiler (G++)
- `make` utility

### Building

To compile the project, simply run:

```bash
make
```

Or, while the program is running, use the `make` command.

### Usage

Run the program by executing the `gg` binary:

```bash
./gg
```

## Commands

- `train`: Train the AI on data from `train.txt`.
- `verbose`: Toggle verbose output.
- `list`: List all currently loaded rules.
- `list all`: List all rules and training data.
- `make`: Rebuild the program from within the tool.
- `=`: Perform a calculation (e.g., `= 5 + 5`).
- `help`: Display the list of valid commands.
- `exit`, `quit`, `x`, `q`: Exit the program.

## Project Structure

- `gg.cpp`: Main program logic.
- `RuleManager.cpp/hpp`: Logic for managing rules and training.
- `Utilities.cpp/hpp`: Helper functions and utilities.
- `rules.txt`: Initial set of rules.
- `train.txt`: Main training dataset.
- `small.txt`, `medium.txt`, `large.txt`: Alternative training datasets.
- `dictionary.txt`: Dictionary used for word lookups.
- `google.sh`: Script for handling external searches.

## License

This project is licensed under the MIT License. See [LICENSE.md](LICENSE.md) for details.
