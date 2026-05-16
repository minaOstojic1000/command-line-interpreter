# C++ Command Line Interpreter

This is an academic C++ project developed for the Object-Oriented Programming course.

The goal of the project was to implement a simplified command line interpreter that reads and executes user commands from the console. The interpreter supports interactive command execution, file input and output, redirection, pipelines, batch command execution, and several built-in commands inspired by real command line interfaces.

The full project specification was implemented, including both the first and second phase requirements.

## Features

- Interactive command-line input
- Custom command prompt
- Command parsing and execution
- Support for quoted arguments
- Input from text arguments or files
- Output to console or files
- Input and output redirection
- Append output redirection
- Pipeline execution between commands
- Batch execution from a text file
- Error handling for invalid commands, syntax errors, semantic errors, and file-related errors

## Supported Commands

| Command | Description |
|--------|-------------|
| `echo` | Prints the input text without changes |
| `prompt` | Changes the command prompt |
| `time` | Prints the current system time |
| `date` | Prints the current system date |
| `touch` | Creates an empty file |
| `truncate` | Clears the contents of a file |
| `rm` | Removes a file |
| `wc` | Counts words or characters |
| `tr` | Replaces or removes text patterns |
| `head` | Prints the first lines of input |
| `batch` | Executes commands from a file |

## Examples

### Echo command

```bash
echo "Hello world"
```

Output:

```text
Hello world
```

### Word count

```bash
wc -w "Lorem ipsum dolor sit amet"
```

Output:

```text
5
```

### Character count

```bash
wc -c "Hello"
```

### Input from file

```bash
wc -w input.txt
```

### Output redirection

```bash
wc -w "Lorem ipsum dolor sit amet" > output.txt
```

### Append output to file

```bash
echo "New line" >> output.txt
```

### Text replacement

```bash
tr "Hello world" -"world" "C++"
```

### Pipeline

```bash
time | tr -":" "." | wc -c > time.txt
```

### Batch execution

```bash
batch commands.txt
```

## How to Build and Run

This project was developed and tested in Visual Studio.

To run the project:

1. Open the project/solution in Visual Studio.
2. Make sure the project is configured as a Console Application.
3. Make sure the project uses a C++20-compatible configuration.
4. Build the project.
5. Run the program.

The program execution starts from `main.cpp`.

After starting the program, the interpreter displays the default command prompt:

```text
$
```

The user can then enter commands interactively.

## Terminal Compilation Note

The project was developed and tested in Visual Studio with C++20, so depending on the installed `g++` version and its C++20 support, compilation through Bash/terminal may not work reliably.

## Project Structure

The project consists of multiple C++ source and header files.

The application starts from:

```text
main.cpp
```

The rest of the implementation is organized across additional `.cpp` and `.h` files that define the interpreter logic, command handling, parsing, input/output behavior, and error handling.

## Concepts Practiced

This project was focused on applying object-oriented programming concepts in C++, including:

- class design
- object-oriented decomposition
- encapsulation
- modularity
- command parsing
- file handling
- input/output streams
- error handling
- dynamic behavior through command objects
- separation of responsibilities between classes

## Notes

This project was developed as an academic assignment and represents a simplified version of a real command line interpreter.

It is intended for learning purposes, especially for practicing C++, object-oriented design, parsing, command execution logic, file handling, redirection, and pipelines.
