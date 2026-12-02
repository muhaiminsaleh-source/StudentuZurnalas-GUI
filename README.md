# Studentu Zurnalas v1.0 (GUI)

A Windows Forms (C++/CLI) desktop application for managing student records, calculating final grades, sorting results, and categorizing students into **Passed** and **Failed** groups.

This project is the GUI and Windows Installer upgrade of my SD1 v1.0 console application: [SD1 v1.0 Console Repository]([YOUR_V1.0_CONSOLE_REPO_LINK])

---

## Features

- **Open File (`File -> Open File`)**: Reads student names, homework scores, and exam scores from a `.txt` file, calculates each student's final grade, and displays the formatted table in the application window.
- **Save Data (`File -> Save Data`)**: Exports the current text editor content directly to a `.txt` file.
- **Save Result File (`File -> Save Result File`)**: Sorts students in descending order by final grade, separates them into **PASSED** ($\ge 5.0$) and **FAILED** ($< 5.0$) lists, updates the display, and saves the output to a `.txt` file.
- **About (`Help -> About`)**: Displays application version, author, and institution details.
- **Windows Installer**: Packaged as `setup.exe` and `.msi` via Microsoft Visual Studio Installer Projects.

---

## Grade Calculation

Final grades are calculated using the standard weighted average formula:

$$\text{Final Grade} = 0.4 \times \text{Homework Average} + 0.6 \times \text{Exam Score}$$

---

## Input File Format

The application expects a space-separated `.txt` file with a header row, followed by student records (Name, Surname, one or more Homework grades, and the final column as the Exam grade):

```text
Name Surname HW1 HW2 HW
