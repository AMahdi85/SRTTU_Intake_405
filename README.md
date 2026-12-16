# SRTTU Intake 405 - Phase 1

Advanced Programming project - Phase 1 (console version).

## Team
| Name | Student ID |
|------|-----------|
|      |           |

## What it does
1. Register a new student (checks national ID, name, gender, phone, rank, major and capacity)
2. Confirm a student (gives a student ID like 40511001) or reject them
3. Show all students or search by national ID
4. Build class sections (sorted by rank, max 20 per section)
5. Major report (confirmed count, average rank, best rank)

## Classes
- `Student` - one student. Has operators `==`, `<`, `<<` and a static counter for student IDs
- `Major` - code, name and capacity of a major
- `Section` - a class group with 20 seats and operator `+=`
- `UniversityError` - error message that gets thrown
- `UniversitySystem` - keeps the arrays and does all the work

## How to run
```
g++ core/*.cpp console/main.cpp -o intake
./intake
```
