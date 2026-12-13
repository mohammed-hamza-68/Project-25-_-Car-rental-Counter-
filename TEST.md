# car rental counter test cases

project 25 - CS212

start with a new run for each test and use option 17 to load the sample cars except in the first test

### 1. empty system
try options 6 7 9 12 13 14 15 and 16 without adding any cars

expected: no cars, no waiting requests and nothing to undo

### 2. load sample cars
choose 17 then 9 and 16

expected: 5 available cars and 0 rented

### 3. add a car
choose 1 and enter ZZZ000 Mitsubishi Lancer Sedan 400
then choose 9

expected: car gets added and we have 6 available cars

### 4. remove a car
choose 2 and enter CCC103
search for it using 8 then check the list using 9

expected: car is not found and only 4 cars are left

### 5. update a car
choose 3 and enter AAA101 then 0 0 0 and 500
check the car using options 8 and 11

expected: the price changes to 500 in both the bst and linked list

### 6. bst search
choose 8 and search for bbb102 then try ZZZ999

expected: first one shows Hyundai Tucson with price 650 even though we used lowercase, second one is not found

### 7. rent a car
choose 4 and enter Ghady GGG202 3
check options 9 and 8 (search for GGG202)

expected: total is 2100, 4 cars left in the available list and GGG202 is rented by Ghady

### 8. linked list search
choose 11 and search for AAA101
rent it to Ali for 3 days using option 4 then search again using 11

expected: car shows up before renting but not after

### 9. return a car
rent GGG202 to Ghady for 3 days using option 4
choose 5 and enter Ghady GGG202 then choose 9

expected: car is back in the list, total is 2100 and 5 cars are available again

### 10. stack and undo
rent AAA101 to Ali for 2 days then BBB102 to Omar for 1 day
choose 12 then 13 then 7 and check 12 again

expected: Omar is the last action so his rental gets cancelled first and Ali's rental stays

### 11. undo a return
rent AAA101 to Ali for 2 days then return it using option 5
choose 7 then search for AAA101 using 8

expected: the return is undone and the car is rented by Ali again

### 12. waiting queue
rent MMM203 to Ali for 2 days
try renting the same car to MM for 3 days then Omar for 1 day
choose 14 and 13 to check the queue
try option 6 while the car is still rented
return the car using 5 (Ali MMM203) then choose 6 and 14 again

expected: MM is first in the queue, nothing gets processed while the car is rented. after the return MM gets the car for 3600 and Omar is still waiting

### 13. sorting
choose option 10 and try each sorting option

expected:
- 3 price: 300 450 650 700 1200
- 1 plate: AAA101 BBB102 CCC103 GGG202 MMM203
- 2 model: 406 Corolla Picanto Tucson X5

### 14. bst display
choose option 15

expected:
- inorder: AAA101 BBB102 CCC103 GGG202 MMM203
- preorder: CCC103 AAA101 BBB102 MMM203 GGG202

### 15. invalid inputs
try adding AAA101 again using option 1 (Toyota Corolla Sedan 450)
try renting AAA101 to Ali for 0 days
try adding ZZZ000 Kia Rio Sedan with price -50
try menu option 99

expected: the program rejects all of these inputs

### 16. wrong return
rent AAA101 to Ali for 2 days
try returning it using 5 with the name Omar
try removing AAA101 using 2

expected: Omar cant return Ali's car and we cant remove it while its rented

### some extra tests

- queue full: rent AAA101 to Ali and make 21 requests for it with different names, only 20 should be saved
- stack full: rent and return AAA101 11 times, only the last 20 actions should stay in history
- duplicate request: rent AAA101 to Ali then try renting it to Omar twice, only one waiting request should be added

### what we checked

we have screenshots for loading the sample cars, showing available cars, adding and removing cars, renting GGG202 for 2100, bst search and adding and showing a waiting request

the rest are expected results from our code and still need to be tested
