# CS 210 Portfolio – Corner Grocer Project

## 1. Project Summary

The Corner Grocer project is a C++ grocery tracking program designed to help a grocery store understand customer purchasing patterns. The program reads grocery item names from an input file, counts how many times each item appears, and stores the results in a map. Users can search for individual items, display all item frequencies, or view a histogram showing the purchase frequency of each item. The program also creates a backup file called frequency.dat to preserve the item frequency information.

## 2. What I Did Particularly Well

I did particularly well in organizing my program using a class called GroceryTracker. I separated different tasks into individual functions, which made the code easier to understand and manage. I also implemented case-insensitive item searching, input validation, file handling, and exception handling. Another feature I am proud of is the histogram, which displays item frequencies visually using asterisks.

## 3. Areas for Improvement

One area where I could improve my code is how grocery items are stored and compared. Currently, the program counts items using their original capitalization, even though the search function ignores capitalization. I could improve this by normalizing item names before storing them so that items with different capitalization are counted together. I could also improve the program by supporting grocery item names containing multiple words and adding more detailed input validation. These changes would make the program more accurate, efficient, and user-friendly.

## 4. Challenges and Resources

One challenging part of this project was working with file input and output while making sure grocery item frequencies were counted correctly. I also had to understand how to organize the program using a class, private and public members, and separate functions. I addressed these challenges by breaking the program into smaller sections, testing the functionality, and using debugging techniques. Resources such as course materials, C++ documentation, and debugging tools will continue to be part of my support network as I develop my programming skills.

## 5. Transferable Skills

This project helped me develop several skills that I can use in future programming courses and professional projects. These include C++ programming, object-oriented programming, working with maps, file handling, input validation, exception handling, and problem-solving. I also gained experience organizing code into reusable functions and using data structures to manage information.

## 6. Maintainability, Readability, and Adaptability

I made my program maintainable and readable by using meaningful variable and function names, comments, consistent formatting, and a class-based structure. I separated the program's responsibilities into functions such as loadData(), getFrequency(), searchItem(), displayAllItems(), and displayHistogram(). This organization makes it easier to understand, troubleshoot, and update individual parts of the program. It also makes the program more adaptable because new features can be added without rewriting the entire application.
