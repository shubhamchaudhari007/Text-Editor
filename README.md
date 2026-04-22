# 📝 Text Editor – C Project

## 🚀 Overview

The Text Editor project is a command-line application developed in C that implements a functional console-based text editing system with undo/redo.

It stores data as:

Lines of Text → Doubly Linked List
Operations History → Stack (Undo / Redo)

---

## 🎯 Features

✏️ Insertion
- Insert text at current cursor position
- Inline editing supported
- Maintains cursor correctly

❌ Deletion
- Deletes characters before cursor
- Prevents invalid deletion
- Stores deleted text for undo

↩️ Undo / Redo
- Multi-level undo and redo
- Uses two stacks (Undo + Redo)

🧭 Cursor Navigation
- Move Up / Down / Left / Right

📂 File Operations
- Open file
- Save file
- Close file

🔍 Search & Replace
- Find text
- Replace all occurrences

---

## 🧠 Concepts Used

- Doubly Linked List
- Stack (Dynamic Array)
- Pointer manipulation
- Memory management (malloc, free)

---

## ⚙️ Technologies Used

Language: C  
Platform: Linux / Windows  
Compiler: GCC  

---

## 🏗️ Project Structure

Text_Editor/
│── main.c
│── text_editor.c
│── text_editor.h

---

## ▶️ How to Run

Compile:
gcc *.c -o text_editor

Run:
./text_editor

---

## 📋 Menu Options

1. insert <text>
2. delete <num>
3. cursor
4. undo
5. redo
6. print
7. open <file>
8. save <file>
9. close
10. find <text>
11. replace <old> <new>
12. exit

---

## 💻 Sample Output

Enter Command : insert hi
Text Inserted successfully

Enter Command : insert hello
Text Inserted successfully

Enter Command : print
Line 1 : hihello

Enter Command : undo
Line 1 : hi

Enter Command : redo
Line 1 : hihello

---

## ⚠️ Limitations

- CLI only (no GUI)
- Fixed buffer size
- No syntax highlighting

---

## 🔮 Future Enhancements

- GUI version
- Syntax highlighting
- Auto-save
- Better memory handling

---

## 🧩 Challenges Faced

- Cursor handling
- Undo/Redo logic
- Memory bugs
- Linked list operations

---

## 📚 Learning Outcomes

- Linked List implementation
- Stack usage in real systems
- Undo/Redo design
- Debugging in C

---

## 📌 Author

Shubham Chaudhari
