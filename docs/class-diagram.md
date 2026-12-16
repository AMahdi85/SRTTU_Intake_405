# Class diagram (Phase 1)

```
UniversitySystem
 ├── Major majors[3]
 ├── Student students[100]
 ├── Section sections[10]
 └── throws UniversityError

Section
 └── Student list[20]

Student
 ├── Gender (enum: MALE, FEMALE)
 ├── Status (enum: REGISTERED, CONFIRMED, REJECTED)
 └── static int nextNumber[3]
```
