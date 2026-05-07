
🏧 ATM System - C++ Console Application
A console-based ATM simulation built with C++ that allows clients to login with their account number and PIN, then perform banking transactions.
> Designed by **ZIAD HEGAGY**
---
📋 Table of Contents
About
Features
Project Structure
Requirements
How to Run
Setup Clients Data
How to Use
---
📌 About
MyATM is a C++ console application that simulates a real ATM machine. Clients log in using their Account Number and PIN Code stored in a local text file, then can withdraw, deposit, or check their balance.
---
✨ Features
Feature	Description
🔐 Login	Authenticate using Account Number + PIN Code
⚡ Quick Withdraw	Preset amounts: 20, 50, 100, 200, 400, 600, 800, 1000
💵 Normal Withdraw	Enter any custom amount (must be multiple of 5)
💰 Deposit	Add funds to your account
📊 Check Balance	View current account balance
🚪 Logout	Return to login screen
---
🗂️ Project Structure
```
ATM/
│
├── ATM.cpp            # Main source file
├── Clients.txt        # ⚠️ Required: client data file (see setup below)
└── README.md
```
---
⚙️ Requirements
OS: Windows (uses `system("cls")` and `system("pause")`)
Compiler: C++11 or later (GCC, MSVC, etc.)
IDE: Visual Studio, Code::Blocks, or command line
---
🚀 How to Run
Using g++ (Command Line)
```bash
# 1. Clone the repository
git clone https://github.com/your-username/ATM.git
cd ATM

# 2. Create the Clients.txt file (see setup below)

# 3. Compile
g++ ATM.cpp -o ATM

# 4. Run
./ATM
```
Using Visual Studio
Create a new Console Application project
Replace the `.cpp` content with `ATM.cpp`
Add `Clients.txt` next to the `.exe` output folder
Press Ctrl + F5 to run
---
🗃️ Setup Clients Data
> ⚠️ The program reads login credentials and account info from **`Clients.txt`**.
> You must create this file manually before running the program.
File Format
Each line represents one client in this format:
```
AccountNumber#//#PinCode#//#Name#//#Phone#//#Balance
```
Example `Clients.txt`
```
A532#//#Z134#//#John Doe#//#01012345678#//#5000.000000
```
Sample Login Credentials
Account Number	PIN Code
`A532`	`Z134`
> 💡 You can add as many clients as you want following the same format.
---
🖥️ How to Use
Run the program → Login Screen appears
Enter your Account Number and PIN Code
Choose from the ATM Main Menu:
`[1]` Quick Withdraw → pick a preset amount
`[2]` Normal Withdraw → enter any amount (multiple of 5)
`[3]` Deposit → enter amount to add
`[4]` Check Balance → view your current balance
`[5]` Logout → go back to Login Screen
After each transaction, press any key to return to the main menu
---
📞 Contact
For issues or contributions, open a pull request or issue on GitHub.
