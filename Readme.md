# Gate CSE

Gate CSE is a learning repository for GATE Computer Science preparation. It combines C programming and data-structure examples with a collection of reference PDFs for core CSE subjects.

## Repository Contents

### C Programming

The `C_Programming/` directory contains standalone C programs:

- `HelloWorld.c` - Basic C program and compiler check.
- `LinkedList.c` - Linked-list demonstrations covering:
  - Unsorted and sorted searching
  - Insertion and deletion at different positions
  - Circular and doubly linked lists
  - Reversal, swapping, min/max lookup, and duplicate removal
  - Dynamic memory allocation and cleanup
- `StacksQueues.c` - Stack and queue demonstrations covering:
  - Array-based and linked-list-based stacks
  - Array-based and linked-list-based queues
  - String reversal and decimal-to-binary conversion
  - Infix-to-postfix conversion and postfix evaluation
  - Quick sort
  - Deques
  - Delimiter matching
  - A simple airline queue simulation

Each demonstration program prints example output to the terminal and includes explanatory comments.

### Reference Material

The `books pdfs/` directory contains reference PDFs for subjects such as algorithms, computer networks, databases, operating systems, theory of computation, digital logic, compiler design, engineering mathematics, and discrete mathematics.

> The PDFs are large and may not be present in a fresh clone if they were added outside Git tracking.

## Prerequisites

- A C compiler, preferably GCC.
- On Windows, MinGW is expected by the checked-in VS Code build task.
- Optional: Visual Studio Code with the C/C++ extension.

The checked-in VS Code configuration expects GCC at `C:\MinGW\bin\gcc.exe` and GDB at `C:\MinGW\bin\gdb.exe`. Update the paths in `C_Programming/.vscode/tasks.json` and `C_Programming/.vscode/launch.json` if your toolchain is installed elsewhere.

## Build and Run

Open a terminal at the repository root.

### Hello World

```powershell
gcc -std=c11 -Wall -Wextra -pedantic C_Programming\HelloWorld.c -o C_Programming\HelloWorld.exe
C_Programming\HelloWorld.exe
```

### Linked List Demonstration

```powershell
gcc -std=c11 -Wall -Wextra -pedantic C_Programming\LinkedList.c -o C_Programming\LinkedList.exe
C_Programming\LinkedList.exe
```

### Stack and Queue Demonstration

`StacksQueues.c` uses `intptr_t` for the airline queue simulation. Compile it with the standard integer definitions included explicitly:

```powershell
gcc -std=c11 -Wall -Wextra -pedantic -include stdint.h C_Programming\StacksQueues.c -lm -o C_Programming\StacksQueues.exe
C_Programming\StacksQueues.exe
```

The `-lm` option links the math library used by the program.

### VS Code

Open `C_Programming/` in VS Code, select a C file, and use the configured build task:

1. Press `Ctrl+Shift+B`.
2. Run the generated `.exe` from the integrated terminal.

The build task compiles the active C file to an executable in the same directory.

## Project Layout

```text
Gate CSE/
├── C_Programming/
│   ├── .vscode/
│   │   ├── launch.json
│   │   └── tasks.json
│   ├── HelloWorld.c
│   ├── LinkedList.c
│   └── StacksQueues.c
├── books pdfs/
├── .gitignore
└── Readme.md
```

## Notes

- Generated executables and object files are ignored by `.gitignore`.
- The C programs are educational demonstrations, not reusable libraries.
- The examples intentionally include detailed comments to explain pointers, dynamic memory, and data-structure operations.

<table width="100%" border="0" cellpadding="16" cellspacing="0">
  <tr>
    <td bgcolor="#FFF3E0">
      <h2>Disclaimer</h2>
      <p>The PDF files in the <code>books pdfs/</code> directory are collected from publicly accessible resources on the internet for personal study and educational reference. They are provided solely to support learning and preparation for GATE Computer Science.</p>
      <p>The repository owner does not claim ownership or copyright over any third-party PDF, book, publication, or other copyrighted material contained in this repository. The materials are not intended to promote, endorse, sell, or commercially distribute any third-party work.</p>
      <p>If you are the copyright holder, an authorized representative, or another person with a legitimate request concerning any material in this repository, please contact the repository owner with the relevant details. The owner will promptly and respectfully review the request and remove the material if requested.</p>
      <p>The repository owner makes no representation regarding the accuracy, completeness, currentness, legality, or copyright status of third-party materials. These materials are provided on an "as is" basis, without warranties of any kind. The owner accepts no responsibility or liability for any use of third-party content.</p>
      <p>This disclaimer does not apply to the original C source code and documentation created for this repository, which is licensed under the MIT License described below.</p>
    </td>
  </tr>
</table>

## License

The original code and documentation in this repository are licensed under the [MIT License](LICENSE).

The MIT License applies only to original repository content. It does not grant any rights to third-party PDFs or other copyrighted materials in the `books pdfs/` directory.
