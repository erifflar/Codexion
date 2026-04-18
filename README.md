*This project has been created as part of the 42 curriculum by erifflar*

## Description
This project talks about coders who need to compile within a certain time to avoid burnout. It is about pthread algorithm management and resource management. You have to learn what pthread is and all about thread management. Imagine a table where coders have a dongle on their left and another on their right, shared with their neighbors, and to compile they need two dongles; but if a neighbor takes the one on the left, you cannot take it back and you have to wait until they finish.

## Instruction
- make  
    to execute the main project  
- make re  
    to rerun the project  
- make clean  
    clean the project  
- make fclean  
    to clean the repository  

## Ressources
https://tala-informatique.fr/index.php?title=C_pthread  
For starting the project  
https://youtu.be/oq29KUy29iQ?si=6kHC4O-Rm5auuxb2  
To know more about mutex  
https://youtu.be/ejPXTOcMRPA?si=8uiv-YzPpTRflJ88  
To know more about edf  

AI was used to debug a lot of errors related to memory leaks

## Structures
```
Codexion/
├── coders
│  ├── init/
│  │ ├── init_coders.c
│  │ ├── init_dongles.c
│  │ ├── init_program.c
│  │ └── init_thread.c
│  ├── scheduler/
│  │ ├── fifo.c
│  │ └── edf.c
│  ├── utils/
│  │ ├── chooser.c
│  │ ├── cooldown.c
│  │ ├── routine.c
│  │ ├── parsing_arg.c
│  │ └── utils.c
│  ├── main.c
│  └── monitoring.c
├── Makefile
└── README.md
```
## Blocking cases handled
In the project, I was blocked by several bugs like the monitoring thread and problems stopping the program properly. For that, I made an infinite monitoring loop that continuously checks for burnout detection or if the program has finished. To stop the program, I added a lot of checks in every action to stop it properly.

## Thread synchronization mechanisms
Basically, I used pthread_t to create, initialize, and run all the threads for the coders. The pthread_mutex is used for memory corruption checking and to prevent taking something that does not exist; it is used to lock resources, for example. The condition variable is used for threads to wait for a certain time and get broadcast when needed. To prevent data races, we use mutex lock and unlock.