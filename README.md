# Intelligent-Network-Traffic-Analyzer
Intelligent Network Traffic Analyzer is a C++ project that monitors network traffic on Windows using the IP Helper API. It measures data transfer, packet counts, and errors, analyzes traffic levels and upload/download activity, detects potential network issues, and generates a final report using Object-Oriented Programming concepts.
# 🌐 Intelligent Network Traffic Analyzer

A C++ project that monitors network traffic on Windows, analyzes data transfer activity, identifies traffic levels, detects packet errors, and generates a final traffic report using Object-Oriented Programming (OOP).

## 📌 About the Project

The **Intelligent Network Traffic Analyzer** is designed to observe network activity and provide useful information about data transmission and reception.

It collects network statistics using the Windows IP Helper API, compares measurements taken at different times, and analyzes network traffic based on data transfer rates, packet counts, and reported errors.

The project demonstrates how C++ and OOP concepts can be used to build a basic network monitoring application.

## ✨ Features

* 📥 Measures data received by the network.
* 📤 Measures data transmitted by the network.
* 📦 Tracks packets sent and received.
* ⚠️ Reports network packet errors.
* 📊 Calculates data transfer rates.
* 🧠 Classifies traffic as LOW, NORMAL, or HIGH.
* 🔄 Identifies download-heavy, upload-heavy, and balanced traffic.
* 🚨 Displays warnings for high traffic and detected packet errors.
* 📈 Tracks the peak traffic rate during measurements.
* 📑 Generates a final network analysis report.

## 🛠️ Technologies Used

| Technology                  | Purpose                                             |
| --------------------------- | --------------------------------------------------- |
| C++                         | Main programming language                           |
| Object-Oriented Programming | Organizes the program using classes and inheritance |
| Windows IP Helper API       | Retrieves network interface statistics              |
| Windows API                 | Provides Windows-specific functionality             |
| GCC / MinGW                 | Compiles the program on Windows                     |

## 🏗️ OOP Concepts Used

The project uses the following Object-Oriented Programming concepts:

* **Classes and Objects:** Organize network statistics, analysis, and report generation.
* **Encapsulation:** Stores network statistics as private data and accesses them through getter functions.
* **Inheritance:** `TrafficAnalyzer` inherits from `NetworkAnalyzer`.
* **Abstraction:** The base class defines an interface for traffic analysis.
* **Polymorphism:** The `analyze()` function overrides the virtual function defined in the base class.
* **Constructors:** Initialize objects when they are created.

## 📂 Project Structure

```text
Intelligent-Network-Traffic-Analyzer/
│
├── project.cpp
├── README.md
└── screenshots/
    └── output.png
```

*Note: The screenshot folder and image are optional. Add them after capturing your program's output.*

## ⚙️ Requirements

Before running the project, ensure you have:

* A Windows operating system.
* A C++ compiler, such as GCC through MinGW.
* Windows SDK headers and libraries required by the program.
* Network interfaces supported by the Windows IP Helper API.

## 🚀 How to Run

### 1. Clone the Repository

```bash
git clone https://github.com/YOUR-USERNAME/Intelligent-Network-Traffic-Analyzer.git
```

Replace `YOUR-USERNAME` with your GitHub username.

### 2. Open the Project Folder

```bash
cd Intelligent-Network-Traffic-Analyzer
```

### 3. Compile the Program

If GCC/MinGW is installed and configured correctly, run:

```bash
g++ project.cpp -o analyzer.exe -liphlpapi
```

### 4. Execute the Program

```bash
analyzer.exe
```

The program performs three network measurements, with a five-second interval for each measurement, and displays the traffic analysis followed by a final report.

## 📊 Analysis and Output

For each measurement, the program displays:

* Data received and transmitted in MB.
* Receive and transmit rates in MB/s.
* Packets received and sent.
* Reported packet errors.
* Traffic level and traffic direction.
* Network activity status.
* Warnings and overall network condition.
### 📸 Program Output

![Intelligent Network Traffic Analyzer Output](screenshots/output.png)

After all three measurements, the final report displays the number of completed measurements, the peak measurement number, the peak traffic rate, and the overall traffic level.

## 🧠 How It Works

1. **Collect Statistics:** Retrieves network interface statistics using the Windows IP Helper API.
2. **Measure Traffic:** Takes network readings before and after a five-second interval.
3. **Calculate Differences:** Determines changes in transferred data, packet counts, and reported errors.
4. **Analyze Activity:** Classifies traffic levels and identifies upload-heavy, download-heavy, or balanced activity.
5. **Detect Warnings:** Reports high traffic and packet errors according to the program's conditions.
6. **Generate Report:** Summarizes the peak traffic measurement and overall traffic level.

## 🎯 Project Objectives

* Understand the practical application of C++ and OOP.
* Learn how to retrieve network interface statistics on Windows.
* Calculate network data transfer rates.
* Analyze network activity using conditional statements.
* Generate a structured report from collected measurements.

## 🔮 Future Improvements

Potential improvements include:

* A graphical user interface (GUI).
* Live traffic monitoring.
* Traffic graphs and visual statistics.
* Exporting reports to a file.
* More detailed network performance analysis.
* Improved handling of network interface counters and measurement errors.

## ⚠️ Limitations

* The current implementation is designed for Windows.
* It collects interface-level statistics rather than inspecting individual network connections or packet contents.
* Traffic classifications use fixed thresholds defined in the code.
* The program performs three measurements instead of continuous monitoring.
* Reported errors and statistics depend on the counters provided by the Windows network interfaces.

## 👩‍💻 Author

**Sharanya Ambeti**

Diploma in Computer Engineering

## 📜 License

This project is available for educational and learning purposes. Add a formal open-source license if you want to specify how others may use, modify, and distribute the code.
