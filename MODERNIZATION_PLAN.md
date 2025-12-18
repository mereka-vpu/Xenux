# MODERNIZATION_PLAN.md

## 1. Mandatory Constraints

The following constraints must be strictly adhered to during any modernization effort:
1.  **DO NOT** change any source file.
2.  **DO NOT** rename files, symbols, macros, paths, or strings.
3.  **DO NOT** convert syntax or operators.
4.  **DO NOT** "fix" legacy code.
5.  **DO NOT** assume developer intent.
6.  **DO NOT** introduce modern semantics.
7.  **DO NOT** treat legacy operators (`=+`, `=-`, `=|`, `=&`, etc.) as compound assignments during this analysis (they are reported only).
8.  **Legacy assignment forms must be REPORTED ONLY, NEVER FIXED.**
9.  **Runtime behavior, evaluation order, memory layout, and aliasing semantics MUST be preserved.**
10. This task is **NOT** a clean-room rewrite; it is a derivative analysis.

## 2. Analysis of Legacy C Patterns

### 2.1 K&R Function Definitions
The entire codebase utilizes K&R (pre-ANSI) function definition syntax. In this style, parameter types are declared after the parameter list but before the function body opening brace.
*   **Examples found:**
    *   `sys/ken/main.c`: `estabur(nt, nd, ns, sep) int nt, nd, ns, sep; { ... }`
    *   `sys/ken/main.c`: `nseg(n) { ... }` (implicit int parameter)
*   **Scope:** This pattern is ubiquitous across all `.c` files in `sys/` and `source/`.

### 2.2 Implicit Int Types
The codebase heavily relies on implicit `int` for return types and parameters.
*   **Implicit Return Types:** Functions without a return type specifier default to returning `int`.
    *   `sys/ken/main.c`: `main()`, `sureg()`, `nseg(n)`
*   **Implicit Parameter Types:** Parameters listed in the function declaration but not typed in the definition default to `int`.
    *   `sys/ken/main.c`: `nseg(n)` (parameter `n` is implicitly `int`)
*   **Implicit Variable Types:**
    *   `sys/ken/main.c`: `icode[]` (implicitly `int` array)

### 2.3 Legacy Assignment Operators
The codebase uses the archaic assignment operators where the equals sign precedes the operator (e.g., `=+` instead of `+=`). These are ambiguous in modern C (e.g., `x=-1` vs `x =- 1`) but consistently mean compound assignment in this historical context.

*   `=+` (Add and assign):
    *   `sys/ken/main.c`: `i=+2`, `a =+ 128`, `a =+ ns`
    *   `source/s7/nroff8.s`: `blockend: .=.+2`
    *   `source/s7/ne2.c`: `eht[yyval] =+ eht[p2]`
*   `=-` (Subtract and assign):
    *   `sys/ken/main.c`: `up =- 8`, `rp =- 8`, `nt =- 128`
    *   `sys/ken/sys4.c`: `u.u_offset[1] =- DIRSIZ+2`
    *   `sys/ken/malloc.c`: `bp->m_addr =- size`
*   `=*` (Multiply and assign):
    *   `sys/conf/mkconf.c`: `n =* 10`
    *   `source/s1/date.c`: `timbuf[0] =* m`
*   `=/` (Divide and assign):
    *   `source/s4/ctime.c`: `d1 =/ 60`
    *   `source/s1/diff1.c`: `for(m=/2;m!=0;m=/2)`
*   `=|` (Bitwise OR and assign):
    *   `sys/ken/main.c`: `proc[0].p_flag =| SLOAD|SSYS`
    *   `sys/dmr/tty.c`: `t_flags =| CRMOD`
*   `=&` (Bitwise AND and assign):
    *   `sys/ken/main.c`: `rootdir->i_flag =& ~ILOCK`
    *   `sys/dmr/dc.c`: `rtp->t_state =& ~WOPEN`
    *   Note: Often used with `~` for clearing bits.
*   `=%` (Modulus and assign):
    *   `source/s1/crypt.c`: `random =% 26`
    *   `source/s1/ac.c`: `mons =% 12`
*   `=^` (Bitwise XOR and assign):
    *   `sys/dmr/vs.c`: `c =^ MAGIC_MAP`
    *   `source/c/c00.c`: `cval =^ 0100000`
*   `=<<` (Left shift and assign):
    *   `sys/dmr/dh.c`: `ttybit =<< 1`
    *   `source/s1/find.c`: `i =<< 3`
*   `=>>` (Right shift and assign):
    *   `sys/ken/fio.c`: `m =>> 3`
    *   `source/s1/ld.c`: `pid =>> 3`

### 2.4 PDP-11 Specific Assumptions
The code is tightly coupled to the PDP-11 architecture.
*   **Memory Mapped I/O:** Hardcoded octal addresses for device registers.
    *   `sys/ken/main.c`: `#define CLOCK1 0177546`
*   **Registers:** Usage of `UISA` and `UISD` segmentation registers (PDP-11 MMU).
*   **Type Sizes:** Assumption that `int` is 16-bit. Pointers and integers are freely interchangeable (often cast or assigned directly).
*   **Endianness:** Implicit reliance on PDP-11 endianness (little-endian for 16-bit words, but mixed for 32-bit longs).
*   **Machine Code:** `icode` array in `sys/ken/main.c` contains raw PDP-11 opcodes.

## 3. C11 Modernization Strategy (NO EXECUTION)

### 3.1 K&R to ANSI Conversion
*   **Strategy:** Use a staged approach.
    1.  Generate ANSI prototypes for all functions without modifying definitions.
    2.  Update function definitions to ANSI style: `type func(type arg)` syntax.
*   **Safety:** Verify that argument types remain consistent with their implicit promotions (e.g., `char` promotes to `int` in K&R).

### 3.2 Explicit Types
*   **Strategy:** Identify all implicit `int` usages.
    *   For return types: Prepend `int`.
    *   For parameters: Add `int` specifier.
    *   For variables: Add `int` specifier.
*   **Safety:** Must ensure that `int` remains 16-bit (using `int16_t` or `short` on modern systems if necessary to preserve overflow behavior) or typedef `int` to a 16-bit type if targeting a modern 32/64-bit platform while maintaining v6 semantics.

### 3.3 Handling Legacy Assignments
*   **Strategy:**
    *   **Phase 1 (Report):** As currently performed, identify all locations.
    *   **Phase 2 (Transform):** Manually or programmatically rewrite `x =+ y` to `x += y`.
    *   **Crucial Safety Check:** The parser must distinguish between `x=-1` (assignment of -1) and `x =- 1` (decrement by 1). In v6 C, `x=-1` was equivalent to `x -= 1`. Modern compilers interpret `x=-1` as `x = -1`. The modernization MUST introduce whitespace or parentheses to force the original intent: `x -= 1`.
*   **Constraint Check:** No automatic conversion is allowed in this task.

### 3.4 Header Inclusion
*   **Strategy:** The current code uses path-relative includes (e.g., `#include "../param.h"`).
    *   Preserve this structure to maintain build integrity.
    *   Add include guards (`#ifndef HEADER_H ...`) to all header files to prevent multiple inclusion issues in modern compilers.

### 3.5 Register Keyword
*   **Strategy:** The `register` keyword is only a hint in C11 and deprecates taking the address of the variable.
    *   Keep `register` keywords as they are valid C11 (mostly).
    *   If address-of (`&`) is used on a `register` variable (invalid in C11), remove the `register` keyword.

### 3.6 Runtime Behavior Preservation
*   **Strategy:**
    *   Use specific fixed-width integer types (`int16_t`) where code relies on 16-bit overflow.
    *   Emulate PDP-11 memory mapped I/O via a compatibility layer or virtualization if porting to user-space.
    *   **Strict Adherence:** No logic changes. If the original code had a bug, preserve the bug.

## 4. "UNIX" Occurrences Analysis

The string "unix" (case-insensitive) appears in various contexts:

*   **Code Strings:**
    *   `source/s1/ed.c`: `"unix"` (used in `unix()` function call or string)
    *   `source/s1/cc.c`: `"unix"` (symbol definition)
    *   `sys/conf/m45.s`: `non-UNIX instructions` (comment)
    *   `source/s2/ps.c`: `"/unix"` (path to kernel image)
*   **Comments:**
    *   `sys/conf.h`: `main unix code`
    *   `sys/tty.h`: `each UNIX character device`
    *   `sys/inode.h`: `file activity in unix`
    *   `sys/filsys.h`: `Definition of the unix super block`
*   **Documentation:**
    *   `README.md`: `UNIX 6th Edition Kernel Source Code`
*   **Macros:**
    *   `source/yacc/source/dextern`: `# define UNIX 1`
    *   `source/yacc/source/y1.c`: `machine = UNIX;`
*   **Build/Run Scripts:**
    *   `sys/run`: `cmp a.out /rkunix`

## 5. "Xenux" Renaming Strategy (PLANNING ONLY)

**Objective:** Rename all instances of "UNIX" to "Xenux".

### 5.1 Phasing
1.  **Macros & Preprocessor Symbols:**
    *   Target: `#define UNIX`
    *   Action: Rename to `#define XENUX`.
    *   Safety: Ensure no collision with existing `XENUX` (unlikely).
2.  **String Literals:**
    *   Target: `"unix"`, `"/unix"`.
    *   Action: Replace with `"xenux"`, `"/xenux"`.
    *   Safety: Watch for length-sensitive buffers. `"/unix"` is 6 chars (incl null). `"/xenux"` is 7 chars. Buffers allocated with `sizeof` will be fine, but hardcoded sizes (e.g. `char path[6]`) will overflow. **Critical Check Required.**
3.  **Comments & Documentation:**
    *   Target: `/* ... unix ... */`, `README.md`.
    *   Action: Textual replacement.
    *   Safety: Low risk.
4.  **Files (Deferred):**
    *   Target: `sys/run` script references `/rkunix`.
    *   Action: Update script references.

### 5.2 Safety Checks
*   **Buffer Overflows:** As noted, changing string length from "unix" (4) to "xenux" (5) increases size.
    *   *Mitigation:* Analyze usage of strings. If used in `db` or `nlist` structs where names are fixed width (often 8 chars in v6 symbol tables), verify limits.
*   **Case Sensitivity:**
    *   "UNIX" -> "XENUX"
    *   "Unix" -> "Xenux"
    *   "unix" -> "xenux"

### 5.3 Verification
*   Grepping for "unix" should return 0 results after execution.
*   Compilation must succeed.
*   Symbol table checks (nm) to verify symbol name changes.
