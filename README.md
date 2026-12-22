[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/grPAAP_q)
# mp2
MP2: Linked Lists

See the mp2.pdf found on canvas for details about the assignment requirements.

You must first clone the template code.  

To clone and then later submit, review HW1 details on Canvas about how 
to use gh and git.

You may need to login if you find you get errors about permissions:

    gh auth login 

To check if you are loggged in use 

    gh auth status

To clone

On the github classroom page with the code look for the green "<> Code"
button.  Select the "GitHub CLI" tab.  Use the copy icon to get the line that
starts with (this is incomplete):

   gh repo clone clemson-ece-2230/mp2-more details

In a terminal on your Ubuntu machine, navigate to a mp2 folder and paste 
the clone command.  Now you will have template files for the assignment.

To submit

In the directory with your code do:

    git add lab2.c ids_support.c llist.c 
    git add datatypes.h ids_support.h llist.h
    git add mytestinput

(you can name the mytestinput file anything you like. Do not submit driver.c)

    git commit -m "final mp2 code"

(You can make the message anything you like.)

    git push

Notice you are not adding any of my testing scripts or testing files.  Just
the code needed to compile and run your program with your one test input file

I will add additional testing files. To get them, first complete the Pull
requests found on your github classroom page.  You need to merge the new files
into your respository.  Then in your local terminal do:

    git pull

(Completing the Pull requests is not needed if you clone your repository from
the template repository after the testing files have been added to the template 
repository.)

