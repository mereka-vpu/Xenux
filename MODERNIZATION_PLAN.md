# Modernization Plan for Legacy UNIX v6 Codebase

This document outlines the analysis of the legacy UNIX v6 codebase and proposes a strategy to modernize it to C11 standards and rename it to "Xenux" without altering runtime behavior.

## 1. Analysis of Legacy Patterns

### 1.1 K&R Function Definitions
The codebase extensively uses pre-ANSI K&R function definitions.
*   **Pattern**: Functions are defined with the argument list in parentheses, followed by declaration of argument types (if any), and then the function body.
*   **Examples**:
    *   `sys/ken/main.c`: `estabur(nt, nd, ns, sep)` where arguments are implicit `int`.
    *   `sys/ken/fio.c`: `closef(fp) int *fp; { ... }` where `fp` is explicitly declared.
*   **Implicit Int**: Many functions and arguments rely on implicit `int` typing.
    *   `main()` in `sys/ken/main.c` (implicit return type).
    *   `nseg(n)` in `sys/ken/main.c` (implicit return and implicit argument type).

### 1.2 Legacy Operators
The codebase uses ancient C assignment operators which are ambiguous in modern C.
*   **Pattern**: `=op` (e.g., `=+`, `=-`, `=*`, `=|`, `=&`).
*   **Ambiguity**: `x =- 1` could be parsed as `x = x - 1` (legacy) or `x = -1` (modern). In this codebase, they represent compound assignment.
*   **Findings**:
    *   `sys/ken/main.c`: `proc[0].p_flag =| SLOAD|SSYS;` (`|=`)
    *   `sys/ken/main.c`: `rootdir->i_flag =& ~ILOCK;` (`&=`)
    *   `source/c/c13.c`: explicit lists of these operators in string tables (`"=+"`, etc.).
    *   `source/s2/sa.c`: `tab[i].cput =+ x;` (`+=`)

### 1.3 Headers and Structure
*   Headers are included using relative paths (e.g., `#include "../param.h"`).
*   There are no standard library headers (freestanding environment).
*   Type definitions like `struct { int integ; };` are used to access raw bytes of integers, relying on specific endianness and alignment (PDP-11).

## 2. C11 Modernization Proposal

**Goal**: Convert to valid C11 syntax while preserving binary semantics.

### 2.1 Function Prototypes
*   **Strategy**: Convert all function definitions to ANSI style.
    *   *From*: `closef(fp) int *fp; { ... }`
    *   *To*: `int closef(int *fp) { ... }` (Explicit return type added if missing).
*   **Implicit Ints**: Explicitly add `int` to all implicit return types and arguments.
    *   *From*: `nseg(n) { ... }`
    *   *To*: `int nseg(int n) { ... }`
*   **Preservation**: Check for any K&R specific behavior (like argument promotion rules) that might change, though for `int` it is generally safe.

### 2.2 Operator Replacement
*   **Strategy**: Replace all occurrences of `=op` with `op=` strictly where used as compound assignment.
    *   `=+` -> `+=`
    *   `=-` -> `-=`
    *   `=*` -> `*=`
    *   `=/` -> `/=`
    *   `=%` -> `%=`
    *   `=&` -> `&=`
    *   `=|` -> `|=`
    *   `=^` -> `^=`
    *   `=<<` -> `<<=`
    *   `=>>` -> `>>=`
*   **Verification**: Manual review or context-aware regex is needed to distinguish `x = -1` (assignment) from `x =- 1` (decrement), though the codebase mostly uses the latter form with space `=- `.

### 2.3 Type Safety and Macros
*   **Register Keyword**: Keep `register` as it is allowed (though deprecated in meaning) in C11, or remove it as compilers ignore it. Recommendation: **Keep it** to minimize diff.
*   **Struct Punning**: The anonymous struct pointers and "type punning" (e.g., `UISA->r[0]`) need to be carefully checked for strict aliasing violations in C11.
    *   *Proposal*: Compile with `-fno-strict-aliasing` to preserve legacy behavior without rewriting the logic.

## 3. "UNIX" Identification

### 3.1 Occurrences
*   **Documentation**: `README.md` ("UNIX 6th Edition...").
*   **Comments**: `sys/inode.h` ("focus of all file activity in unix").
*   **Macros**: `source/yacc/source/dextern` (`# define UNIX 1`).
*   **Variables/Assignments**: `source/yacc/source/y1.c` (`machine = UNIX;`).
*   **Strings**: `source/s2/ps.c` (`"/unix"`).
*   **Filenames**: None found directly in the file list `sys` or `source` root, but `sys/run` references `/rkunix`.

## 4. "Xenux" Renaming Strategy

**Goal**: Rename "UNIX" to "Xenux" safely.

### 4.1 Global Replacement Rules
*   **Case Sensitive**:
    *   `UNIX` -> `XENUX` (Macros, upper-case docs)
    *   `Unix` -> `Xenux` (Title case docs)
    *   `unix` -> `xenux` (Lowercase docs, filenames, paths)
*   **Scope**:
    *   Comments
    *   String literals (e.g., `"/unix"` -> `"/xenux"`)
    *   Macro definitions and usages.

### 4.2 Specific Handling
*   **`#define UNIX 1`**: Rename to `#define XENUX 1`. Update all usages (`machine = UNIX` -> `machine = XENUX`).
*   **Paths**:
    *   If `unix` appears in a filesystem path string (like `/unix` kernel image), change it to `/xenux`.
    *   Update build scripts (like `sys/run`) to generate `xenux` binaries instead of `unix` binaries (e.g., `cp a.out /rkxenux`).
*   **Symbol Names**:
    *   `unix()` function in `source/s1/ed.c`: Rename to `xenux()`.
    *   `unix` string in symbol table (`source/s1/cc.c`): Change string content to "xenux".

### 4.3 Safety Verification
*   **Grep Verification**: After applying changes, grep for `unix` (case-insensitive) should yield zero results except for unavoidable external URLs (if we decide to keep those, though the task says "identify all occurrences").
*   **Build Check**: Ensure no build scripts reference missing `unix` files.

## 5. Summary of Actions
1.  **Refactor**: Apply C11 syntax updates (prototypes, operators, explicit ints).
2.  **Rename**: Apply Textual replacement of UNIX -> XENUX in all identified contexts.
3.  **Verify**: Compile and check for regression (outside scope of this plan but implied).

This plan ensures modernization to C11 compliance while strictly maintaining the logic and runtime characteristics of the original system.
