*This project has been created as part
of the 42 curriculum by majnaou.*

# Get Next Line

## Description
This project implements a function called get_next_line() that reads and returns one line at a time from a file descriptor. Each call retrieves the next line until the end of the file is reached. The function must handle different buffer sizes and manage the data that remains between calls. While this may sound simple, there are several complexities that make this a challenging and engaging project.

## Instructions

```bash
git clone git@vogsphere-v2.1337.ma:vogsphere/intra-uuid-0f541aaf-5736-4566-95aa-15c327cc64ed-7817493-majnaou get_next_line
cd get_next_line

# For the mandatory part:
    # Add this to your main.c file: #include "get_next_line.h"
    cc -Wall -Wextra -Werror main.c get_next_line.c get_next_line_utils.c -o program
    ./program
    # To test with a different buffer size, use this:
    cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c -o program

# For the bonus part:
    # Add this to your main.c file: #include "get_next_line_bonus.h"
    cc -Wall -Wextra -Werror main.c get_next_line_bonus.c get_next_line_utils_bonus.c -o program
    ./program
```

## Resources

- [Handling a File by its Descriptor in C](https://www.codequoi.com/en/handling-a-file-by-its-descriptor-in-c/)
- [Local, Global and Static Variables in C](https://www.codequoi.com/en/local-global-static-variables-in-c/)
- [Medium article about GNL](https://medium.com/@ayogun/master-file-i-o-operations-with-42s-get-next-line-project-5fb001d1fff5)

## AI Usage
- I use AI to find information quickly, but understanding the concepts and debugging the code are my own responsibility.

## Chosen Algorithm

I use a buffered reading algorithm. I read the file in chunks of BUFFER_SIZE, store the data in a saved stash, search for the newline delimiter, return one line, and keep the remaining data for the next call.

### Example
```text
Suppose BUFFER_SIZE = 10 and the file contains: "hello\nworld\n"

First call:
    read() → "hello\nworl"
                ↓
              stash
                ↓
        return "hello\n"

The stash still contains "worl".

When you call get_next_line() again:
        stash = "worl"
                ↓
        read() → "d\n"
                ↓
        stash = "world\n"
                ↓
        return "world\n"

So the important idea is:
The stash remembers the data that belongs to the next line.
```

## Bonus

The bonus version allows get_next_line() to handle multiple file descriptors at the same time.

Each file descriptor keeps its own remaining data, so reading from one file descriptor does not affect the others.
