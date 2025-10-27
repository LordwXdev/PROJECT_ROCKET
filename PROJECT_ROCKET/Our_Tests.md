# Our_Tests.md

This file lists 8 test scripts (commands) to run the program against example datasets in `test_files/`. For each test: purpose, required test file(s), command to run (interactive menu simulated with here-doc), expected output (or substring to check), and pass criteria.

Notes:
- From project root (WSL) build with: gcc *.c -o rocketdb
- Run tests with: ./rocketdb <<EOF ... EOF
- Place CSV test files under `test_files/` (examples below).

---

## Test 01 — Load valid file
Purpose: verify importing a clean CSV adds all rows and no warning is printed.  
Test file: test_files/valid.csv (all rows valid).  
Command:
```bash
./rocketdb <<EOF
1
test_files/valid.csv
9
EOF
```
Expected output (contains):
- "Loading data"
- no "invalid line(s) were skipped" message
Pass criteria: program imports all rows; no skip warning.

---

## Test 02 — Load file with invalid lines
Purpose: invalid/malformed lines are skipped and counted.  
Test file: test_files/with_invalid.csv (contains 2 invalid lines).  
Command:
```bash
./rocketdb <<EOF
1
test_files/with_invalid.csv
9
EOF
```
Expected output (contains):
- "invalid line(s) were skipped during import"
- "2 invalid line(s) were skipped during import." (or number matching file)
Pass criteria: warning printed with correct skipped count.

Automated check example:
```bash
./rocketdb <<EOF > /tmp/out.txt
1
test_files/with_invalid.csv
9
EOF
grep -q "invalid line(s) were skipped" /tmp/out.txt && echo PASS || echo FAIL
```

---

## Test 03 — Add a record (valid ID & date)
Purpose: test interactive Add (menu option 2) validates ID and date and adds record.  
No test CSV required.  
Command (example adds ID R12345):
```bash
./rocketdb <<EOF
2
R12345
2025-10-20
Falcon9
TestMission
CapeCanaveral
2
9
EOF
```
Expected output (contains):
- no "Invalid ID format" or "Invalid date format" messages
- subsequent searches will return the added ID
Pass criteria: record present after add (verify with search test).

---

## Test 04 — Search by ID (in-depth)
Purpose: verify in-depth search by ID finds a record. Assumes record R12345 exists (added or in CSV).  
Command:
```bash
./rocketdb <<EOF
1
test_files/valid.csv
3
1
SLV001
9
EOF
```
Expected output (contains):
- "ID: SLV001"
- date/vehicle/mission/site/status lines for that record
Pass criteria: the block with "ID: R12345" appears.

---

## Test 05 — Range search (start_date / end_date)
Purpose: verify date-range search prints records within inclusive date range.  
Test file: test_files/dates.csv (contains records with dates across range).  
Command:
```bash
./rocketdb <<EOF
1
test_files/with_invalid.csv
7
2025-01-01
2025-02-31
9
EOF
```
Expected output (contains):
- one or more "ID: ..." entries whose Date lines are between 2025-01-01 and 2025-12-31
Pass criteria: at least one output line with "Date: 2025-" or other expected dates.

---

## Test 06 — Update record (change date)
Purpose: update an existing record's date and verify change persists.  
Precondition: record with ID UPT001 exists.  
Command:
```bash
./rocketdb <<EOF
1
test_files/with_invalid.csv
5
SLV001
2025-12-31
-
-
-
-
9
EOF
```

Expected contains: "Date: 2025-12-31"  
Pass criteria: updated date appears in search output.

---

