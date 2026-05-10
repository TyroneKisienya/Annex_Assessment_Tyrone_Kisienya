SELECT ID, NAME from STUDENT
ORDER BY SCORE DESC, ID ASC
LIMIT 3;

-- This SQL query selects the ID and NAME of students from the STUDENT table, 
-- orders them by their SCORE in descending order (highest score first), and in case of a tie in scores, 
-- it orders them by their ID in ascending order. Finally, it limits the results to the top 3 students.

-- create database STUDENT;
-- use STUDENT;

-- create table STUDENT (
--     ID UNIQUE NOt NULL,
--     NAME varchar(255),
--     SCORE int);

-- insert into STUDENT (ID, NAME, SCORE) values (1, 'BRIAN', 100);
-- insert into STUDENT (ID, NAME, SCORE) values (2, 'ALICE', 10);
-- insert into STUDENT (ID, NAME, SCORE) values (3, 'BRENDA', 84);
-- insert into STUDENT (ID, NAME, SCORE) values (4, 'David', 84);