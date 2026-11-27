# To-Do List | C Task Management CLI

![Language](https://img.shields.io/badge/Language-C11-A8B9CC?logo=c&logoColor=white)
![Build](https://img.shields.io/badge/Build-CMake-064F8C?logo=cmake&logoColor=white)
![Interface](https://img.shields.io/badge/Interface-CLI-555555)

A lightweight command-line task management application written in C, demonstrating dynamic data structures, manual memory management, modular programming and persistent file storage.

**Author:** Mahdi Ben Halima

## Overview

The application manages a collection of tasks through a French-language interactive terminal menu. Each task contains a title, description, deadline and integer priority. Tasks are stored in a dynamically allocated linked queue and restored from a local text file when the application starts.

This project focuses on fundamental C programming and data structure implementation without external libraries or a database.

## Implemented features

| Feature | Behavior |
|---|---|
| Add a task | Collect task details and append the task to the queue |
| Display tasks | Traverse the linked list and print all stored task fields |
| Remove a task | Remove the oldest task using FIFO ordering |
| Persistent storage | Load tasks at startup and save the queue on explicit exit |
| Memory management | Allocate queue nodes dynamically and release them after removal or shutdown |
| Stack module | Separate linked LIFO stack implementation, not connected to the current CLI |

Priority and deadline are stored as task attributes; the current application does not sort tasks by priority or deadline, edit individual tasks, or remove an arbitrary selected task.

## System architecture

```mermaid
flowchart TD
    U["User / terminal"] --> M["main.c — interactive menu"]
    M --> Q["file.c — linked FIFO queue"]
    Q --> T["tache.h — task record"]
    Q --> S["sauvegarde.txt — text persistence"]
    S --> Q
    P["pile.c — standalone LIFO stack"] --> T
    V["util.c — string and date helpers"]
```

The stack and utility modules are part of the repository but are not used by the main application flow.

## Data model

The task structure is declared in `tache.h`:

```c
typedef struct
{
    char titre[100];
    char description[250];
    char date_limite[11];
    int priorite;
} Tache;
```

The fixed-size character arrays reserve space for the terminating null character. The deadline field is intended to hold a date in DD/MM/YYYY format. Calendar validation is not currently enforced by the menu.

## Data structures and algorithms

### FIFO linked queue

The active task manager uses a singly linked list. Enqueue traverses to the last node and appends a new task; dequeue removes the first node and frees its memory.

```text
Head
  |
  v
[Task A] -> [Task B] -> [Task C] -> NULL
   ^                       ^
 Remove oldest           Append
```

| Operation | Function | Time complexity |
|---|---|---|
| Initialize | initialiserFile | O(1) |
| Enqueue | enfiler | O(n) |
| Dequeue | defiler | O(1) |
| Empty check | FileEstVide | O(1) |
| Display | afficherFile | O(n) |
| Free all nodes | libererFile | O(n) |
| Load n tasks into an empty queue | chargerTachesDepuisFichier | O(n²) |
| Save tasks | sauvegarderTachesDansFichier | O(n) |

The queue stores O(n) nodes. The enqueue operation is linear because the implementation does not maintain a tail pointer.

### LIFO linked stack

The standalone stack module implements push, pop, empty checks, traversal and cleanup. Push and pop are designed to operate at the head in O(1). The current pop implementation requires a null-check correction before it is safe to call on an empty stack.

## Repository structure

```text
to_do_liste/
├── main.c             # Menu, input and application lifecycle
├── tache.h            # Task data structure
├── file.c             # Queue operations and text persistence
├── file.h             # Queue interface
├── pile.c             # Standalone stack operations
├── pile.h             # Stack interface
├── util.c             # String and date helper functions
├── util.h             # Utility interface
├── CMakeLists.txt     # C11 build configuration
├── sauvegarde.txt     # Existing local storage example
└── to do liste.cbp    # Code::Blocks project configuration
```

Legacy IDE configuration and compiled artifacts are also present in the current repository. They are not needed to build the source.

## Getting started

### Requirements

- A C compiler such as GCC or Clang.
- CMake 3.20 or newer for the supplied CMake build configuration.
- A writable working directory for the local save file.

### Clone

```bash
git clone https://github.com/MahdiBenHalima/to_do_liste.git
cd to_do_liste
```

### Build the active CLI

The main application only requires the queue module. Compile it directly to avoid including the standalone utility and stack modules:

```bash
gcc -std=c11 -Wall -Wextra main.c file.c -o todo
```

On Windows with MinGW:

```powershell
gcc -std=c11 -Wall -Wextra main.c file.c -o todo.exe
.\todo.exe
```

On Linux or macOS:

```bash
./todo
```

The current queue header contains an inconsistent struct tag, so compilers may report incompatible pointer types. Strict compiler configurations can reject the build. See Known limitations below.

### CMake build

The existing CMake target includes all source modules:

```bash
cmake -S . -B build
cmake --build build
```

The executable location depends on the selected generator and configuration. The utility source currently lacks the standard header for isdigit, so a strict compiler may reject the full build until that issue is fixed.

## Example usage

The following illustrates the menu provided by the current source, not a captured test run:

```text
=== MENU ===
1. Ajouter une tache
2. Afficher les taches
3. Supprimer une tache
4. Sauvegarder et quitter
Votre choix :
```

For example, enter option 1 to add a task with a title, description, deadline and priority. Option 2 displays the tasks in insertion order, option 3 removes the oldest task, and option 4 saves the queue and exits.

## Persistence format

The application uses a relative file path, `sauvegarde.txt`, in the current working directory. Each task is serialized as four consecutive lines:

```text
Review data structures
Practice linked lists and queues
15/12/2026
2
```

This is an illustrative record, not the repository's existing saved data. The file is rewritten when the user selects the save-and-exit option. There is no automatic save after each operation. To experiment without changing the existing sample file, launch the executable from a separate writable directory.

## Engineering concepts demonstrated

- C structures, pointers and pointers to pointers.
- Dynamic memory allocation with malloc and deallocation with free.
- Singly linked lists and FIFO/LIFO data structures.
- Modular interfaces using header files.
- Standard C file I/O with fopen, fgets, fprintf and fclose.
- Terminal interaction and fixed-size string buffers.
- Algorithmic complexity analysis and basic build configuration.

## Known limitations and improvement opportunities

The repository preserves an early implementation of the project. Source inspection identified the following improvement opportunities:

- Correct the queue's self-referential struct declaration and include ctype.h in the utility source.
- Check an empty stack before dereferencing its head in pop.
- Validate numeric input, string lengths and complete calendar dates; correct the standalone date-validation condition.
- Handle incomplete or malformed persistence records and propagate save/allocation failures to the menu.
- Maintain a queue tail pointer for O(1) insertion.
- Add editing, arbitrary-task removal or priority-based ordering if required.
- Exclude generated binaries and local IDE metadata from future commits.
- Introduce automated regression tests and compiler/sanitizer checks.

## Validation status

This README is based on inspection of the actual versioned C source and build configuration. No successful build, runtime test or benchmark is asserted here; the repository does not currently contain an automated test suite.

---

**Mahdi Ben Halima** — [GitHub profile](https://github.com/MahdiBenHalima)
