# 📸 SCREENSHOT & DOCUMENTATION GUIDE

## Step-by-Step: Project Ko Run Karna Aur Screenshots Lena

---

## 🎯 COMPLETE WORKFLOW

### **PHASE 1: Project Setup & Compilation**

### **PHASE 2: Screenshots Lena (20 Screenshots)**

### **PHASE 3: Word Document Mein Add Karna**

---

# PHASE 1: PROJECT SETUP ⚙️

## Step 1: Terminal Open Karein

### **Option A: VS Code Terminal (Recommended)**

1. VS Code mein project folder open karein
2. Press `Ctrl + ~` (Terminal open hoga)
3. Ya **Terminal → New Terminal**

### **Option B: PowerShell**

1. Project folder mein right-click
2. "Open in Terminal" ya "Open PowerShell window here"

---

## Step 2: Project Compile Karein

### **Command Run Karein:**

```powershell
cd "e:\4th semester tasks\OS-LABS\OS-PROJECT\Shell-Command-Interpreter"
```

**⚠️ Important:** Agar aap Linux environment mein hain to directly ye command chalayein:

```bash
make clean
make
```

**⚠️ Agar Windows hai to WSL (Windows Subsystem for Linux) chahiye:**

### **Windows Mein Setup (Agar WSL nahi hai):**

#### Option 1: Install WSL (Recommended)

```powershell
# PowerShell as Administrator mein run karein:
wsl --install
# Restart karein
# Ubuntu install hoga
```

#### Option 2: Use MinGW/MSYS2

```powershell
# MSYS2 install karein from https://www.msys2.org/
# Phir MSYS2 terminal mein:
pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-make
```

---

## Step 3: Compilation Check

### **Command:**

```bash
make clean
make
```

### **Expected Output:**

```
rm -rf build/*.o cashx
gcc -Wall -Wextra -std=c11 -Iinclude -D_GNU_SOURCE -c src/main.c -o build/main.o
gcc -Wall -Wextra -std=c11 -Iinclude -D_GNU_SOURCE -c src/core/executor.c -o build/core/executor.o
gcc -Wall -Wextra -std=c11 -Iinclude -D_GNU_SOURCE -c src/core/interpreter.c -o build/core/interpreter.o
...
gcc -o cashx build/main.o build/core/executor.o ... -pthread -lm
Build successful: cashx
```

### **Verify Executable:**

```bash
ls -la cashx
# Ya Windows mein:
dir cashx*
```

---

# PHASE 2: SCREENSHOTS LENA 📸

## 🎯 Total 20 Screenshots Chahiye:

1. ✅ Compilation Success
2. ✅ Shell Startup Banner
3. ✅ Basic Commands (pwd, cd, echo)
4. ✅ ls Command Output
5. ✅ Simple Pipeline (ls | grep)
6. ✅ Complex Pipeline (3 stages)
7. ✅ Output Redirection (>)
8. ✅ Append Redirection (>>)
9. ✅ Input Redirection (<)
10. ✅ Background Job Start
11. ✅ Jobs Command
12. ✅ calc Command Examples
13. ✅ search Command Output
14. ✅ count Command Output
15. ✅ History Command
16. ✅ Two Shells Sharing History
17. ✅ Shared Memory Demo
18. ✅ Thread Log File
19. ✅ Supervisor Cleanup
20. ✅ Project File Structure

---

## 📸 SCREENSHOT 1: Compilation Success

### **Command:**

```bash
make clean
make
```

### **Screenshot Kab Lein:**

Jab "Build successful: cashx" dikhe

### **Screenshot Kaise Lein:**

- **Windows:** `Win + Shift + S` (Snipping Tool)
- **Linux:** `Shift + PrtScn`
- **Mac:** `Cmd + Shift + 4`

### **Save As:** `01_compilation_success.png`

---

## 📸 SCREENSHOT 2: Shell Startup Banner

### **Command:**

```bash
./cashx
```

### **Dikhega:**

```
╔════════════════════════════════════════════════════════════╗
║              CASH-X Shell v1.0.0                         ║
║        Custom Advanced Shell - eXtended                   ║
║                                                            ║
║  Developed by:                                             ║
║    • Muhammad Maauz Mansoor                                ║
║    • Muhammad Zain Riaz                                    ║
║    • Zahid Zafar                                           ║
║                                                            ║
║  Features: Multithreading | Shared Memory | IPC           ║
║            Pipes | Redirection | Job Control               ║
╚════════════════════════════════════════════════════════════╝

user@hostname:~/path$
```

### **Screenshot Lein:** Full banner with prompt

### **Save As:** `02_shell_startup.png`

---

## 📸 SCREENSHOT 3: Basic Built-in Commands

### **Commands (Ek Ke Baad Ek):**

```bash
pwd
cd src
pwd
cd ..
echo "Testing CASH-X Shell"
```

### **Screenshot Kab Lein:**

Saare commands run hone ke baad - full terminal output dikhe

### **Save As:** `03_basic_commands.png`

---

## 📸 SCREENSHOT 4: ls Command (External Program)

### **Command:**

```bash
ls -la
```

### **Yeh Dikhega:**

Files ka detailed list with permissions, size, date

### **Screenshot Lein:** Complete output

### **Save As:** `04_ls_command.png`

---

## 📸 SCREENSHOT 5: Simple Pipeline

### **Command:**

```bash
ls -la | grep .c
```

### **Yeh Dikhega:**

Sirf .c files ki list

### **Screenshot Lein:** Command aur output dono

### **Save As:** `05_simple_pipeline.png`

---

## 📸 SCREENSHOT 6: Complex 3-Stage Pipeline

### **Command:**

```bash
ls -la | grep src | wc -l
```

### **Output:**

Number showing count of lines with "src"

### **Extra Command:**

```bash
find . -name "*.c" | head -10 | wc -l
```

### **Save As:** `06_complex_pipeline.png`

---

## 📸 SCREENSHOT 7: Output Redirection (>)

### **Commands:**

```bash
echo "This is output redirection test" > output_test.txt
cat output_test.txt
```

### **Dikhega:**

- Pehle echo command (no output on screen)
- Phir cat se file content dikhe

### **Save As:** `07_output_redirection.png`

---

## 📸 SCREENSHOT 8: Append Mode (>>)

### **Commands:**

```bash
echo "First line" > append_test.txt
echo "Second line" >> append_test.txt
echo "Third line" >> append_test.txt
cat append_test.txt
```

### **Dikhega:**

Teen lines ek saath

### **Save As:** `08_append_mode.png`

---

## 📸 SCREENSHOT 9: Input Redirection (<)

### **Commands:**

```bash
wc -l < append_test.txt
wc -w < append_test.txt
```

### **Dikhega:**

Line count aur word count

### **Save As:** `09_input_redirection.png`

---

## 📸 SCREENSHOT 10: Background Job Start

### **Command:**

```bash
sleep 20 &
```

### **Dikhega:**

```
[Job] Started background process: PID 12345
user@hostname:~/path$
```

Prompt immediately wapas aa jayega

### **Save As:** `10_background_job.png`

---

## 📸 SCREENSHOT 11: Jobs Command

### **Commands:**

```bash
sleep 30 &
sleep 40 &
jobs
```

### **Dikhega:**

```
[1]  Running    sleep 30    (PID: 12346)
[2]  Running    sleep 40    (PID: 12347)
```

### **Save As:** `11_jobs_list.png`

---

## 📸 SCREENSHOT 12: calc Command (Calculator)

### **Commands:**

```bash
calc 5 + 3
calc 10 - 4
calc 3 * 7
calc 20 / 4
calc 2 + 3 * 4
calc (2 + 3) * 4
```

### **Dikhega:**

```
8
6
21
5
14
20
```

### **Save As:** `12_calc_command.png`

---

## 📸 SCREENSHOT 13: search Command

### **Commands:**

```bash
search "*.c" src/builtins/
search "main.c" .
```

### **Dikhega:**

List of matching files with full paths

### **Save As:** `13_search_command.png`

---

## 📸 SCREENSHOT 14: count Command

### **Commands:**

```bash
count -l README_NEW.md
count -w README_NEW.md
count README_NEW.md
```

### **Dikhega:**

```
Lines: 507
Words: 2543
Lines: 507
Words: 2543
Characters: 18452
```

### **Save As:** `14_count_command.png`

---

## 📸 SCREENSHOT 15: History Command

### **Command:**

```bash
history
history 10
```

### **Dikhega:**

List of previous commands with numbers

### **Save As:** `15_history_command.png`

---

## 📸 SCREENSHOT 16 & 17: Shared Memory Demo (2 Screenshots)

### **Important: Do Terminals Chahiye**

#### **Terminal 1:**

```bash
./cashx
echo "Shell 1 - First command"
echo "Shell 1 - Second command"
history
```

**Screenshot 1:** Terminal 1 output
**Save As:** `16_shell1_history.png`

#### **Terminal 2 (New Terminal Window):**

```bash
cd "e:\4th semester tasks\OS-LABS\OS-PROJECT\Shell-Command-Interpreter"
./cashx
echo "Shell 2 - Testing shared memory"
history
```

**Screenshot 2:** Terminal 2 showing SAME history from Terminal 1
**Save As:** `17_shell2_shared_history.png`

---

## 📸 SCREENSHOT 18: Thread Log File

### **Commands:**

```bash
# Exit shell pehle
exit

# Log file dekhen
cat ~/.cashx_log
# Ya Windows mein:
type %USERPROFILE%\.cashx_log
```

### **Dikhega:**

Log entries with timestamps showing background thread activity

### **Save As:** `18_logger_thread.png`

---

## 📸 SCREENSHOT 19: Supervisor Cleanup

### **Commands:**

```bash
./cashx
sleep 100 &
sleep 200 &
sleep 300 &
jobs
exit
```

### **Output:**

```
[1]  Running    sleep 100    (PID: 12350)
[2]  Running    sleep 200    (PID: 12351)
[3]  Running    sleep 300    (PID: 12352)
Terminating all background jobs...
Exiting CASH-X shell...
```

**Phir Verify Karein:**

```bash
ps aux | grep sleep
```

**Dikhega:** No processes (cleanup successful)

### **Save As:** `19_supervisor_cleanup.png`

---

## 📸 SCREENSHOT 20: Project File Structure

### **Command:**

```bash
tree
# Ya agar tree nahi hai:
ls -R
# Ya Windows mein:
tree /F
```

### **Dikhega:**

Complete directory structure with all files

### **Alternative:** VS Code mein file explorer ka screenshot

### **Save As:** `20_project_structure.png`

---

# PHASE 3: WORD DOCUMENT MEIN ADD KARNA 📄

## Method 1: Direct Insert (Recommended)

### **Step 1: Word Document Open Karein**

```
Double-click: OS_Project_Report.docx
```

### **Step 2: Section 7 (Results and Discussion) Mein Jaye**

- Scroll down to "7. Results and Discussion"
- "Functional Testing Results" section dhoondhein

### **Step 3: Screenshots Insert Karein**

#### **For Each Screenshot:**

1. **Position Cursor:**

   - Test case ke neeche click karein
   - Example: "Test Case 1: Basic Command Execution" ke neeche

2. **Insert Image:**

   - **Insert → Pictures → This Device**
   - Ya simply **Ctrl + drag** screenshot file

3. **Image Ko Format Karein:**

   **Right-click on image → Format Picture:**

   - **Size:**

     - Width: 6 inches (ya 15 cm)
     - ✅ Lock aspect ratio

   - **Position:**

     - ✅ In line with text (default)
     - Ya **With Text Wrapping → Top and Bottom**

   - **Border (Optional):**
     - Right-click → Format Picture → Line
     - Solid line, 1 pt, Gray color

4. **Add Caption:**
   - **References → Insert Caption**
   - Caption: "Figure X: [Description]"
   - Example: "Figure 1: Shell Startup Banner"

---

## Screenshot Placement Guide

### **Section 7.1: Functional Testing Results**

#### **Test Case 1: Basic Command Execution**

**Text:**

```
Input: ls -la
Expected: List files with details
Result: ✅ PASS - Correct output displayed
```

**Insert Screenshot:** `04_ls_command.png`
**Caption:** "Figure 1: Basic ls command execution"

---

#### **Test Case 2: Pipeline Execution**

**Text:**

```
Input: ls -l | grep txt | wc -l
Expected: Count of .txt files
Result: ✅ PASS - Correct count displayed
```

**Insert Screenshots:**

- `05_simple_pipeline.png` - Caption: "Figure 2: Simple two-stage pipeline"
- `06_complex_pipeline.png` - Caption: "Figure 3: Complex three-stage pipeline"

---

#### **Test Case 3: I/O Redirection**

**Text:**

```
Input: echo "Hello World" > output.txt
Expected: File created with content
Result: ✅ PASS
```

**Insert Screenshots:**

- `07_output_redirection.png` - Caption: "Figure 4: Output redirection"
- `08_append_mode.png` - Caption: "Figure 5: Append mode redirection"
- `09_input_redirection.png` - Caption: "Figure 6: Input redirection"

---

#### **Test Case 4: Background Execution**

**Insert Screenshots:**

- `10_background_job.png` - Caption: "Figure 7: Background job execution"
- `11_jobs_list.png` - Caption: "Figure 8: Jobs list display"

---

#### **Test Case 5: Custom Commands**

**Insert Screenshots:**

- `12_calc_command.png` - Caption: "Figure 9: Calculator command demonstration"
- `13_search_command.png` - Caption: "Figure 10: File search command"
- `14_count_command.png` - Caption: "Figure 11: File statistics command"

---

#### **Test Case 6: History Management**

**Insert Screenshots:**

- `15_history_command.png` - Caption: "Figure 12: Command history display"
- `16_shell1_history.png` - Caption: "Figure 13: Shell instance 1 history"
- `17_shell2_shared_history.png` - Caption: "Figure 14: Shell instance 2 showing shared history"

---

#### **Test Case 7: Thread Safety**

**Insert Screenshot:**

- `18_logger_thread.png` - Caption: "Figure 15: Logger thread output in log file"

---

#### **Test Case 9: Supervisor Cleanup**

**Insert Screenshot:**

- `19_supervisor_cleanup.png` - Caption: "Figure 16: Supervisor terminating background jobs"

---

### **Section 6: Implementation Details**

**Beginning mein add karein:**

**Insert Screenshots:**

- `01_compilation_success.png` - Caption: "Figure 17: Successful project compilation"
- `02_shell_startup.png` - Caption: "Figure 18: CASH-X Shell startup banner"
- `20_project_structure.png` - Caption: "Figure 19: Project directory structure"

---

## Method 2: Create a Separate "Screenshots" Section

### **Option: Add New Section in Report**

**After Section 6 (Implementation), Before Section 7 (Results):**

### **Add This:**

```
## 6.4 Visual Documentation

This section presents screenshots demonstrating the working implementation
of CASH-X Shell and its features.

### 6.4.1 Shell Initialization

[Insert Screenshot: 02_shell_startup.png]
Figure 1: CASH-X Shell startup displaying banner and prompt

### 6.4.2 Basic Command Execution

[Insert Screenshot: 03_basic_commands.png]
Figure 2: Built-in commands (pwd, cd, echo) execution

[Insert Screenshot: 04_ls_command.png]
Figure 3: External command execution using fork/exec

### 6.4.3 Pipeline Implementation

[Insert Screenshot: 05_simple_pipeline.png]
Figure 4: Two-stage pipeline demonstrating IPC

[Insert Screenshot: 06_complex_pipeline.png]
Figure 5: Three-stage pipeline with find, head, and wc

... [Continue with all screenshots]
```

---

## 📋 Quick Checklist for Word Document

### **Before Adding Screenshots:**

- [ ] All 20 screenshots liye
- [ ] Proper filenames (01 to 20)
- [ ] Screenshots clear aur readable hain
- [ ] Word document backup liya

### **While Adding:**

- [ ] Har screenshot sahi test case ke neeche
- [ ] Consistent size (6 inches width)
- [ ] Captions add kiye
- [ ] Sequential figure numbering
- [ ] Proper alignment

### **After Adding:**

- [ ] Table of Figures update kiya (References → Update Table)
- [ ] All images properly displayed
- [ ] Page breaks check kiye
- [ ] Document saved

---

## 🎨 Professional Formatting Tips

### **1. Consistent Image Sizing:**

```
All screenshots: 6 inches width
Maintain aspect ratio
Center alignment
```

### **2. Add Border to Images:**

```
Format Picture → Line → Solid Line
Color: Gray (RGB: 128, 128, 128)
Width: 1 pt
```

### **3. Caption Format:**

```
Font: Same as body (usually Calibri or Times New Roman)
Size: 10 pt
Style: Italic
Position: Below image
```

### **4. Page Breaks:**

```
Agar image page ke beech mein break ho raha:
- Image se pehle: Insert → Page Break (Ctrl + Enter)
```

### **5. Image Compression (File Size Reduce):**

```
Click image → Format → Compress Pictures
- Resolution: 220 ppi (good quality)
- ✅ Delete cropped areas of pictures
This will reduce document size
```

---

## 🔥 Pro Tips

### **Tip 1: Use Snipping Tool Shortcuts**

```
Windows + Shift + S → Rectangle snip
Automatically copies to clipboard
Paste directly in Word: Ctrl + V
```

### **Tip 2: Sequential Screenshots**

```
Name files with numbers:
01_, 02_, 03_...
Easier to track and insert
```

### **Tip 3: Take Extra Screenshots**

```
Har test case ke 2-3 screenshots lein
Best wala choose kar sakte hain baad mein
```

### **Tip 4: Terminal Font Size**

```
Terminal ka font size baRha dein before screenshots
Settings → Appearance → Font Size: 14 or 16
Screenshots mein text clearly readable hoga
```

### **Tip 5: Clean Terminal**

```
Har major screenshot se pehle:
clear
Ya Ctrl + L
Clean, professional look
```

---

## 📊 Final Document Structure

```
OS_Project_Report.docx
│
├── Title Page
├── Table of Contents
├── 1. Introduction
├── 2. Problem Statement
├── 3. Objectives
├── 4. Literature Review
├── 5. System Design & Methodology
│   └── [Diagrams]
├── 6. Implementation Details
│   ├── 6.1 Language & Tools
│   ├── 6.2 System Calls
│   ├── 6.3 Module Details
│   └── 6.4 Visual Documentation ← [Screenshots Section]
│       ├── Figure 1: Compilation
│       ├── Figure 2: Shell Startup
│       ├── Figure 3-16: Feature Demos
│       └── Figure 17-19: Architecture
├── 7. Results and Discussion
│   └── [Test Results with Screenshots]
├── 8. Conclusion
├── 9. References
└── Evaluation Sheet
```

---

## ⚠️ Common Mistakes to Avoid

### ❌ **Don't:**

1. Screenshot mein personal info na dikhe (if sensitive)
2. Blurry ya unclear screenshots na lein
3. Terminal window half-cut na ho
4. Error messages wale screenshots na dalen (unless intentional)
5. Same screenshot multiple times na use karen

### ✅ **Do:**

1. High resolution screenshots (at least 1080p)
2. Full terminal window capture karen
3. Commands clearly visible hon
4. Output complete dikhe
5. Consistent terminal theme

---

## 🚀 Quick Start Commands (Copy-Paste Ready)

### **All Commands in Sequence:**

```bash
# 1. Compile
cd "e:\4th semester tasks\OS-LABS\OS-PROJECT\Shell-Command-Interpreter"
make clean
make

# 2. Start Shell
./cashx

# 3. Basic Commands
pwd
cd src
pwd
cd ..
echo "Testing CASH-X"

# 4. External Commands
ls -la

# 5. Pipelines
ls | grep .c
ls -la | grep src | wc -l
find . -name "*.c" | head -10

# 6. Redirections
echo "Output test" > output.txt
cat output.txt
echo "Line 1" > test.txt
echo "Line 2" >> test.txt
cat test.txt
wc -l < test.txt

# 7. Background Jobs
sleep 20 &
sleep 30 &
jobs

# 8. Custom Commands
calc 5 + 3
calc 2 + 3 * 4
calc (2 + 3) * 4
search "*.c" src/
count README_NEW.md

# 9. History
history
history 10

# 10. Exit & Cleanup
exit
```

---

## 🎯 Final Steps

### **After All Screenshots Added:**

1. **Update Table of Figures:**

   - References → Update Table
   - Ya Ctrl + A (select all) → F9 (update fields)

2. **Check Page Numbers:**

   - Scroll through document
   - Ensure proper pagination

3. **Save Multiple Versions:**

   - OS_Project_Report_Final.docx
   - OS_Project_Report_With_Screenshots.docx
   - OS_Project_Report_Backup.docx

4. **Convert to PDF (for submission):**

   - File → Save As → PDF
   - OS_Project_Report.pdf

5. **Verify PDF:**
   - All images visible
   - All text readable
   - No formatting issues

---

## 💾 Backup Strategy

```
Create folder: Project_Submission/
├── Code/
│   └── Shell-Command-Interpreter/ (complete project)
├── Report/
│   ├── OS_Project_Report.docx
│   ├── OS_Project_Report.pdf
│   └── Screenshots/ (all 20 screenshots)
├── VIVA_PREPARATION_GUIDE.md
└── README.txt (instructions)
```

---

## ✅ Final Checklist Before Submission

- [ ] Project compiles successfully
- [ ] All 20 screenshots liye
- [ ] Screenshots Word mein properly add hue
- [ ] Captions sab jagah add hain
- [ ] Figure numbers sequential hain
- [ ] Document formatting consistent hai
- [ ] PDF version bana liya
- [ ] Backup folder ready hai
- [ ] Project working condition mein hai
- [ ] Viva guide padh li

---

## 🌟 YOU'RE ALL SET!

**Ab aap ready hain:**

1. ✅ Project run kar sakte hain
2. ✅ Screenshots le sakte hain
3. ✅ Word mein add kar sakte hain
4. ✅ Professional report ready hai
5. ✅ Viva ke liye prepared hain

**Best of luck! Allah aapki madad kare! 🚀**
