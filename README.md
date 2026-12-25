# SWYNEX Technologies – Embedded Systems Internship
## Task 03: Test Sensor Logic

### 1. Project Overview
This project tests simulated sensor data using C programming.

The program identifies missing sensor values, invalid numeric values, normal readings, and out-of-range readings.

### 2. Technologies Used
- Programming Language: C
- Compiler: GCC 16.2.0
- Compiler Environment: MSYS2 UCRT64
- Editor: Visual Studio Code
- Operating System: Windows

### 3. Project Structure

```text
Embedded Systems Internship Task-3/
│
├── data/
│   ├── practice-data.csv
│   └── data-dictionary.csv
│
├── src/
│   └── sensor_tester.c
│
├── tests/
│   └── test_cases.csv
│
├── validation/
│   ├── missing-test.csv
│   ├── invalid-test.csv
│   └── out-of-range-test.csv
│
├── output/
│   ├── test-results.csv
│   ├── missing-results.csv
│   ├── invalid-results.csv
│   └── out-of-range-results.csv
│
├── evidence/
│   ├── normal-test.png
│   ├── missing-test.png
│   ├── invalid-test.png
│   └── out-of-range-test.png
│
├── sensor_tester.exe
└── README.md
```

### 4. Testing Logic

| Condition | Expected Result |
|---|---|
| Value less than or equal to threshold | NORMAL |
| Value greater than threshold | OUT_OF_RANGE |
| Empty sensor value | MISSING |
| Non-numeric sensor value | INVALID |

### 5. Test Results

Four test cases were executed.

| Test Case | Description | Result |
|---|---|---|
| TC-01 | Original sensor records | PASS |
| TC-02 | Missing sensor value | PASS |
| TC-03 | Invalid sensor value | PASS |
| TC-04 | Out-of-range sensor value | PASS |

### 6. How to Compile

Open PowerShell in the project folder and run:

```powershell
& "C:\msys64\ucrt64\bin\gcc.exe" src/sensor_tester.c -o sensor_tester.exe
```

### 7. How to Execute

Original sensor data:

```powershell
.\sensor_tester.exe data/practice-data.csv output/test-results.csv
```

Missing value test:

```powershell
.\sensor_tester.exe validation/missing-test.csv output/missing-results.csv
```

Invalid value test:

```powershell
.\sensor_tester.exe validation/invalid-test.csv output/invalid-results.csv
```
