# Corner Grocer Project (CS 210 Project Three)

## Summarize the project and what problem it was solving.
This project created a program for the Corner Grocer to analyze daily purchase records. The goal was to determine how often each item was bought so the store could organize its produce section more effectively. This is accomplished by reading a text file of transactions, counting the frequency of each item, writing the results to a data file, and providing a menu for users to view item counts or a histogram.

## What did you do particularly well?
I feel like I handled file input and output pretty well by using a map structure to store and count items accurately. My menu system was simple and I implemented input validation to prevent invalid entries, which could've lead to crashes in the program. I also feel that I followed clean coding practices with clear variable names and descriptive comments.

## Where could you enhance your code? How would these improvements make your code more efficient, secure, and so on?
I feel like I could definitely create a GUI for the user to interact with, rather than printing out information to a terminal. This would make the program more user-friendly, and would also allow me to practice frontend languages, like JavaScript or HTML. Also, I feel I could improve code security by handling some common errors, such as corrupt text files, or text files so improperly formatted that my helper function would be useless.

## Which pieces of the code did you find most challenging to write, and how did you overcome this? What tools or resources are you adding to your support network?
The most challenging part was normalizing item names so that capitalization and spacing didn’t impact the count. I solved this by writing a helper function to format all input consistently, but that took awhile for me to come up with.

## What skills from this project will be particularly transferable to other projects or course work?
This project strengthened my understanding of classes, maps, file handling, and input validation. These skills will help me in future software engineering and data processing assignments. I also practiced breaking a problem into smaller parts and documenting my code for readability.

## How did you make this program maintainable, readable, and adaptable?
I used descriptive names for functions and variables, consistent indentation, and clear comments. I kept logic modular by using a class for frequency tracking and separate functions for input, output, and menu handling. This structure makes it easier to add new features, like reading multiple input files or exporting to different formats, without rewriting the entire program. Note: This is why I love languages like Java and C++, classes make things a lot easier to manage in my opinion.
