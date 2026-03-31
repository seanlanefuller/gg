This is an AI program called gg which is short for GiGi.
You ask it simple questions and it answers.

It starts with an initial set of rules from rules.txt.
Use the train command to do the training.
The first time it needs to, it loads dictionary.txt.

There are a few commands:

train - trains on data from train.txt
verbose - toggles verbosity
exit,quit,x,q - quit the program
list - list the rules
list all - list the rules and training data
make - run make in the current directory to build itself
= - Do a calculation
help - display a list of valid commands

The training data and rule data are in question/response pairs separated by a newline.

train.txt - the training data
small.txt - a small training dataset
medium.txt - a medium sized training dataset
large.txt - a large training dataset

In the question, there can be * instead of words.
In the response $1 refers to the word that matched the first * and so on.

If the character following the $ is not a digit, then it has some built-in dynamic variables.

$a = apple
$b = banana
$m = run make in the current folder
$n = return GiGi
$t = get the current time and date

The program is currently not very good at training.  It just adds the rules.
In the future, it should smartly add rules, split rules, and combine rules.

It has an old dictionary that is uses to look up words in dictionary.txt.

If it can't find anything then it will google it for you.



