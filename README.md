# CS 210 – Corner Grocer Item Tracker

## Summarize the project and what problem it was solving.
The Corner Grocer Item Tracker is a C++ program that helps a grocery store analyze purchasing patterns. The program reads purchase records from an input file and calculates the frequency of each item purchased. It has a menu-driven interface that allows the user to look up the frequency of a particular item, display the frequencies of all items, or produce a histogram of the frequencies. It also creates a backup file containing the frequency data.

## What did you do particularly well?
I believe I did well with organizing the program using object-oriented programming principles. By separating the item-tracking functionality into its own class, I kept the main function simple and organized the code by responsibility. I also implemented input validation and exception handling to prevent unexpected program behavior and provide meaningful error messages.

## Where could you enhance your code? How would these improvements make your code more efficient, secure, and so on?
One improvement would be to let users specify the input and backup file locations rather than relying on predefined filenames. This would make the application more adaptable to different environments and datasets. I could also implement automated unit tests to verify item frequency calculations, input validation, and file handling. These tests would improve the application's reliability and help identify errors introduced during future development.

## Which pieces of the code did you find most challenging to write, and how did you overcome this? What tools or resources are you adding to your support network?
The most challenging part of this project was determining how to handle errors without causing the program to behave unpredictably. I tested scenarios such as invalid menu selections and missing input files to identify where additional safeguards were needed. This helped me anticipate potential problems during development rather than waiting to address them after they occurred. Moving forward, I plan to use Visual Studio’s debugging tools and online C++ reference materials more often to strengthen my troubleshooting skills.

## What skills from this project will be particularly transferable to other projects or course work?
The skills I developed through this project include object-oriented programming, file handling, data structures, exception handling, and input validation. These skills are transferable across programming languages and software development projects. In particular, working with data structures to process and organize information will be valuable when developing applications that require storing, retrieving, and analyzing data.

## How did you make this program maintainable, readable, and adaptable?
I separated the program into header and implementation files, chose descriptive names for variables and methods, and added comments to explain key sections of code. Each method handles a specific responsibility, making the program easier to understand and maintain. This modular structure also lets individual features be modified or expanded without requiring major changes to unrelated parts of the program.
