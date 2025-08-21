# 🔗 Pipex

> Unix pipe mechanism reimplementation in C - Connecting commands like a shell pipeline

[![42 School](https://img.shields.io/badge/42-School-000000?style=flat-square&logo=42&logoColor=white)](https://42.fr/)
[![Language](https://img.shields.io/badge/language-C-blue?style=flat-square)](https://en.wikipedia.org/wiki/C_(programming_language))
[![System](https://img.shields.io/badge/system-Unix/Linux-orange?style=flat-square)](https://en.wikipedia.org/wiki/Unix)

---

## 🎯 Project Overview

Pipex is a systems programming project from 42 School that recreates the powerful Unix pipe mechanism. It demonstrates process management, inter-process communication, and file handling by implementing a pipeline that connects two commands, mimicking the shell's pipe (`|`) operator functionality.

### 🌟 What Makes It Special

- **⚡ Real Process Management**: Uses actual `fork()` and `pipe()` system calls
- **🔄 Command Chaining**: Seamlessly connects command output to input
- **📁 File I/O Mastery**: Handles input/output redirection like a pro
- **🛡️ Bulletproof Error Handling**: Comprehensive error management
- **🎯 Shell Equivalence**: Perfect recreation of shell pipe behavior

---

## 💡 How It Works

### The Magic Behind Pipes

```
┌─────────┐    ┌─────────┐    ┌─────────┐    ┌─────────┐
│  file1  │───▶│  cmd1   │───▶│  cmd2   │───▶│  file2  │
└─────────┘    └─────────┘    └─────────┘    └─────────┘
     ▲              ▲              ▲              ▲
   input        process 1      process 2       output
```

**Shell equivalent:** `< file1 cmd1 | cmd2 > file2`

### Process Architecture

1. **🏗️ Setup Phase**: Creates pipe and opens files
2. **🍴 Fork Operations**: Spawns two child processes
3. **🔗 Connection**: Links processes via pipe file descriptors
4. **⚙️ Execution**: Commands run simultaneously in pipeline
5. **🧹 Cleanup**: Parent waits and collects exit statuses

---

## 🚀 Quick Start

### Prerequisites
- Unix/Linux system
- GCC compiler
- Make utility

### Installation

```bash
# Clone and build
git clone [your-repo-url] pipex
cd pipex
make
```

### Basic Usage

```bash
./pipex infile "command1" "command2" outfile
```

### 💫 Real-World Examples

```bash
# Text processing pipeline
./pipex data.txt "grep ERROR" "wc -l" error_count.txt
# Shell equivalent: < data.txt grep ERROR | wc -l > error_count.txt

# Data transformation
./pipex users.csv "cut -d',' -f1" "sort -u" unique_users.txt
# Shell equivalent: < users.csv cut -d',' -f1 | sort -u > unique_users.txt

# Log analysis
./pipex access.log "grep '404'" "head -10" top_errors.txt
# Shell equivalent: < access.log grep '404' | head -10 > top_errors.txt

# File processing
./pipex input.txt "tr '[:lower:]' '[:upper:]'" "rev" output.txt
# Shell equivalent: < input.txt tr '[:lower:]' '[:upper:]' | rev > output.txt
```

---

## 🏗️ Architecture Deep Dive

### Core Data Structure

```c
typedef struct s_pipex {
    pid_t   pid1;        // First child process ID
    pid_t   pid2;        // Second child process ID
    int     tube[2];     // Pipe file descriptors [read, write]
    int     infile;      // Input file descriptor
    int     outfile;     // Output file descriptor
} t_pipex;
```

### Process Flow Visualization

```
Parent Process
    │
    ├─ Create pipe()
    ├─ Open files
    │
    ├─ fork() ──────┐
    │               │
    ├─ fork() ──────┼────┐
    │               │    │
    │           Child 1  Child 2
    │               │    │
    │         ├─ cmd1    ├─ cmd2
    │         ├─ write   ├─ read
    │         └─ exit    └─ exit
    │
    ├─ wait(pid1)
    ├─ wait(pid2)
    └─ cleanup
```

---

## 📁 Project Structure

```
📁 pipex/
├── 📄 Makefile              # Build configuration
├── 📄 pipex.h               # Headers and structures
├── 🎯 core/
│   ├── 📄 pipex.c           # Main program logic
│   ├── 📄 process.c         # Process management
│   └── 📄 path.c            # Command path resolution
├── 🛠️ utils/
│   ├── 📄 string_utils.c    # String manipulation
│   ├── 📄 ft_split.c        # Command parsing
│   └── 📄 putstr.c          # Output utilities
└── 🔧 error/
    └── 📄 error.c           # Error handling
```

---

## 🔧 System Calls Mastery

### Essential System Calls Used

| System Call | Purpose | Usage in Pipex |
|-------------|---------|----------------|
| `fork()` | 🍴 Create process | Spawn command processes |
| `pipe()` | 🔗 Create pipe | Inter-process communication |
| `execve()` | ⚙️ Execute program | Run shell commands |
| `dup2()` | 🔀 Duplicate FD | Redirect stdin/stdout |
| `wait()` | ⏳ Wait for child | Synchronize processes |
| `open()` | 📂 Open file | Access input/output files |

### File Descriptor Management

```
Process 1:                Process 2:
┌─────────────┐          ┌─────────────┐
│    stdin    │◄─────────┤   infile    │
│   stdout    │─────────►│   pipe[1]   │
└─────────────┘          │    stdin    │◄─────────┤ pipe[0] │
                         │   stdout    │─────────►│ outfile │
                         └─────────────┘
```

---

## 🧪 Testing & Validation

### Test Categories

#### ✅ Basic Functionality
```bash
# Simple command chain
./pipex input.txt "cat" "wc -l" output.txt

# Compare with shell
< input.txt cat | wc -l > expected.txt
diff output.txt expected.txt
```

#### 🔍 Edge Cases
```bash
# Non-existent input file
./pipex missing.txt "cat" "wc -l" output.txt

# Invalid commands
./pipex input.txt "invalidcmd" "wc -l" output.txt

# Permission issues
./pipex /etc/shadow "cat" "wc -l" output.txt
```

#### 📊 Complex Pipelines
```bash
# Multi-argument commands
./pipex data.csv "cut -d',' -f2,4" "sort -n" sorted.txt

# Commands with options
./pipex log.txt "grep -v DEBUG" "tail -20" filtered.txt
```

---

## 🎯 42 School Requirements

### Mandatory Features
- ✅ Recreate shell pipe behavior exactly
- ✅ Handle two commands in pipeline
- ✅ Proper file I/O redirection
- ✅ Process management with `fork()`
- ✅ Error handling with appropriate codes
- ✅ Memory leak prevention

### Grade Expectations
- **Perfect (100)**: All tests pass, clean code, no leaks
- **Good (80-99)**: Minor issues in edge cases
- **Acceptable (60-79)**: Basic functionality works
- **Fail (<60)**: Core features missing or broken

---

## 🚨 Common Pitfalls & Solutions

### Memory Management
```c
// ❌ Wrong: Memory leak
char **args = ft_split(cmd, ' ');
execve(path, args, envp);

// ✅ Correct: Proper cleanup
char **args = ft_split(cmd, ' ');
if (execve(path, args, envp) == -1)
    free_array(args);
```

### File Descriptor Leaks
```c
// ✅ Always close unused descriptors
close(pipe_fd[0]);  // Close read end in writer
close(pipe_fd[1]);  // Close write end in reader
```

### PATH Resolution
```c
// ✅ Handle commands with and without full paths
if (access(cmd, X_OK) == 0)
    return (ft_strdup(cmd));
return (find_in_path(cmd, envp));
```

---

## 🔍 Error Codes Reference

| Exit Code | Meaning | Example |
|-----------|---------|---------|
| `0` | ✅ Success | All operations completed |
| `1` | 🚫 General error | File permissions, usage |
| `127` | 🔍 Command not found | Invalid command name |
| `128+n` | 💥 Signal termination | Process killed by signal |

---

## 🛠️ Development Tools

### Debugging Commands
```bash
# Memory leak detection
valgrind --leak-check=full ./pipex input.txt "cat" "wc" output.txt

# Trace system calls
strace -f ./pipex input.txt "grep test" "wc -l" output.txt

# Process monitoring
ps aux | grep pipex
```

### Testing Script
```bash
#!/bin/bash
# test_pipex.sh
echo "Testing basic functionality..."
echo "Hello World" > test_input.txt
./pipex test_input.txt "cat" "wc -w" test_output.txt
echo "Expected: 2"
echo "Got: $(cat test_output.txt)"
```

---

## 🤝 Contributing

Want to improve Pipex? Here's how:

1. **Fork** the repository
2. **Create** a feature branch (`git checkout -b feature/awesome-improvement`)
3. **Commit** your changes (`git commit -m 'Add awesome improvement'`)
4. **Push** to the branch (`git push origin feature/awesome-improvement`)
5. **Open** a Pull Request

### Code Style Guidelines
- Follow 42 Norm coding standards
- Use descriptive variable names
- Comment complex logic
- Handle all error cases

---

## 📚 Learning Resources

- [Unix System Calls](https://man7.org/linux/man-pages/man2/syscalls.2.html)
- [Process Management in C](https://www.gnu.org/software/libc/manual/html_node/Processes.html)
- [Inter-Process Communication](https://tldp.org/LDP/lpg/node7.html)
- [File Descriptors Deep Dive](https://www.bottomupcs.com/file_descriptors.xhtml)

---

## 📜 License

This project is part of the 42 School curriculum. Educational use only.

---

## 👨‍💻 Author

**fel-khat** - *Systems Programming Enthusiast*

- GitHub: [@fel-khat](https://github.com/fel-khat)
- 42 Intranet: `fel-khat`

---

<div align="center">

**🌟 Star this repo if Pipex helped you understand Unix pipes! 🌟**

*Crafted with passion at 42 School*

</div>
