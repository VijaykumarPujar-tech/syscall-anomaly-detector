# 🛡️ System Call Anomaly Detector

## 📌 Overview

System Call Anomaly Detector is an advanced Linux Kernel Module (LKM) developed for Linux Kernel Programming.

The project monitors system call activity in real time using Linux **kprobes** and detects suspicious process behavior based on:

- High syscall frequency
- Repeated failed file access attempts
- Runtime configurable anomaly thresholds

The module provides:

- Real-time kernel-level monitoring
- Multi-process tracking
- Runtime anomaly detection
- `/proc` filesystem integration
- Live terminal dashboard

This project demonstrates practical concepts of:

- Linux Kernel Modules
- Kernel instrumentation
- kprobes
- Proc filesystem
- Kernel-user communication
- System monitoring
- Runtime configuration

---

# 🚀 Features

## ✅ Kernel Monitoring Features

- Linux Kernel Module (LKM)
- kprobe-based syscall interception
- Real-time process monitoring
- Multi-process tracking
- System call counting
- Failed access detection
- Dynamic anomaly classification

---

## ✅ User Interaction Features

- `/proc/anomaly_monitor`
- `/proc/anomaly_threshold`
- Runtime threshold configuration
- Live monitoring dashboard
- Real-time statistics display

---

## ✅ Security Features

- Suspicious syscall activity detection
- Repeated failed access detection
- Runtime anomaly alerts
- User process filtering

---

# 🧠 Working Principle

The module hooks into Linux kernel functions using **kprobes**.

The hooked syscall-related function:

```text
do_sys_openat2
```

is monitored whenever a process accesses files.

For every monitored process:

1. Process ID and process name are identified
2. System call count is updated
3. Failed access attempts are tracked
4. Threshold comparison is performed
5. Anomaly status is generated

If a process exceeds the configured threshold, it is marked as:

```text
ANOMALY
```

---

# 🏗️ Architecture

```text
+----------------------+
| User Process         |
| (ls, cat, nano etc.) |
+----------+-----------+
           |
           v
+----------------------+
| Linux System Calls   |
| openat(), read()     |
+----------+-----------+
           |
           v
+----------------------+
| kprobe Hook          |
| do_sys_openat2       |
+----------+-----------+
           |
           v
+----------------------+
| Kernel Monitoring    |
| Process Tracking     |
| Syscall Counting     |
| Fail Detection       |
+----------+-----------+
           |
           v
+----------------------+
| /proc Filesystem     |
| anomaly_monitor      |
| anomaly_threshold    |
+----------+-----------+
           |
           v
+----------------------+
| Live Dashboard       |
| Shell Monitoring UI  |
+----------------------+
```

---

# 🧰 Technologies Used

| Technology | Purpose |
|---|---|
| C Programming | Kernel module development |
| Linux Kernel Modules | Kernel extension |
| kprobes | Kernel instrumentation |
| Proc Filesystem | Kernel-user communication |
| Shell Scripting | Live monitoring dashboard |
| Git & GitHub | Version control |

---

# 📁 Project Structure

```text
syscall-anomaly-detector/
│
├── src/
│   └── monitor.c
│
├── scripts/
│   └── live_monitor.sh
│
├── screenshots/
│
├── report/
│
├── Makefile
├── README.md
└── .gitignore
```

---

# ⚙️ Build Instructions

## 1️⃣ Clone Repository

```bash
git clone https://github.com/VijaykumarPujar-tech/syscall-anomaly-detector.git
cd syscall-anomaly-detector
```

---

## 2️⃣ Compile Module

```bash
make
```

---

## 3️⃣ Insert Module

```bash
sudo insmod monitor.ko
```

---

## 4️⃣ Remove Module

```bash
sudo rmmod monitor
```

---

# 📊 Monitoring Interface

## View Monitoring Data

```bash
cat /proc/anomaly_monitor
```

---

## Example Output

```text
PID     PROCESS   COUNT   FAILS   STATUS
4012    ls        210     0       ANOMALY
4020    cat       15      10      NORMAL
```

---

# 🔧 Dynamic Threshold Configuration

## View Current Threshold

```bash
cat /proc/anomaly_threshold
```

---

## Change Threshold Dynamically

```bash
echo 100 | sudo tee /proc/anomaly_threshold
```

This updates anomaly detection threshold during runtime without recompiling the kernel module.

---

# 🧪 Test Cases

---

## ✅ Generate High Syscall Activity

```bash
for i in {1..30}; do ls > /dev/null; done
```

Expected Result:

```text
ANOMALY DETECTED
```

---

## ✅ Generate Failed Access Attempts

```bash
for i in {1..10}; do cat fake.txt > /dev/null; done
```

Expected Result:

```text
FAIL COUNT increases
```

---

# 🖥️ Live Monitoring Dashboard

Run the live dashboard:

```bash
./scripts/live_monitor.sh
```

The dashboard continuously refreshes and displays real-time monitored process activity.

---

# 📌 Detection Logic

A process is classified as anomalous if:

- System call frequency exceeds threshold
- Repeated suspicious access failures occur

Example:

```text
ANOMALY DETECTED -> PID: 4012 | Process: ls
```

---

# 📸 Screenshots

## Example Screenshots to Add

- Kernel module insertion
- `/proc/anomaly_monitor`
- Dynamic threshold update
- Live dashboard
- Anomaly detection logs

Store screenshots inside:

```text
screenshots/
```

---

# 🚀 Future Improvements

- Time-window based anomaly detection
- Machine learning integration
- eBPF support
- Network syscall monitoring
- User-space graphical dashboard
- SQLite/MySQL logging backend
- Email/alert notification system

---

# 🔒 Applications

- Linux security monitoring
- Malware behavior analysis
- Intrusion detection systems
- Educational kernel research
- System auditing
- Process behavior analytics

---

# 📚 Linux Kernel Concepts Demonstrated

- Linux Kernel Modules (LKM)
- kprobes
- Proc Filesystem
- Kernel-user communication
- Runtime kernel configuration
- System call monitoring
- Process tracking
- Kernel logging

---

# 👨‍💻 Authors

Linux Kernel Programming Project

Developed for academic and educational purposes.

---

# 📜 License

This project is developed for educational and research purposes only.

---
