# ODBC Size Check - Network Traffic Analysis for ABAP Cloud ODBC

> **Disclaimer**: This README was generated and is maintained by artificial intelligence. While efforts are made to ensure accuracy, please verify any technical details and configurations before implementation.

This project analyzes ODBC calls to ABAP in Cloud ODBC service bindings to determine whether responses are compressed or uncompressed by capturing and analyzing TCP network traffic.

## Project Purpose

This project was built to check if ODBC calls to the ABAP in Cloud ODBC service binding are returning responses in compressed or uncompressed format. While the `pyodbc` library in Python (with SAP drivers) can successfully make these ODBC calls, it doesn't provide visibility into:

- Whether the data arrived compressed or uncompressed
- The actual network payload size (vs. the decompressed client-side data size)

Since ODBC calls are TCP-based (not HTTP), we can't rely on HTTP headers or compression indicators. Instead, this project captures TCP traffic and analyzes the packets to understand the network-level data characteristics.

## Why Docker?

The SAP ODBC drivers used by our team are designed for Linux x86_64 architecture, but development often happens on different platforms (like Mac Apple Sillicon). Docker ensures:

- **Cross-platform compatibility**: Runs on any machine regardless of host architecture
- **Consistent environment**: Everyone can run the project with identical dependencies
- **Driver compatibility**: Linux x86_64 drivers work properly in the containerized environment

## How It Works

1. **ODBC Connection**: Uses `pyodbc` with SAP-provided drivers to connect to ABAP Cloud ODBC service
2. **Data Retrieval**: Executes SQL queries against the service binding
3. **Traffic Capture**: Captures TCP packets during the ODBC communication
4. **Analysis**: Analyzes packet sizes and patterns to determine compression characteristics

## Project Structure

```
odbc_size_check/
├── .env                     # Environment variables (credentials)
├── .gitignore              # Git ignore patterns
├── docker-compose.yml      # Docker Compose configuration
├── Dockerfile              # Docker image definition
├── main.py                 # Main Python script
├── requirements.txt        # Python dependencies
├── capture.sh              # Network traffic capture script
└── ext_libs/ODBC/          # SAP ODBC drivers and libraries
    ├── ODBC_driver_for_ABAP.so
    ├── libsapcrypto.so
    └── other SAP libraries
```

## Prerequisites

- Docker installed on your system
- Docker Compose (usually comes with Docker Desktop)

## Quick Start

### 1. Configure Environment Variables

Create a `.env` file with your ABAP Cloud ODBC credentials:

```bash
HOST=your-host.abap.eu10.hana.ondemand.com
USERNAME=your-username
PASSWORD=your-password
SERVICE_BINDING=/your/service/binding
ENTITY=YourEntity
```

### 2. Run the Complete Analysis

```bash
# Build and start the container (this will run the full analysis)
docker-compose up
```

This single command will:
- Build the Docker container
- Start packet capture
- Execute the ODBC query
- Analyze the network traffic
- Display compression analysis results

### 3. Understanding the Output

The analysis will show output like this:

```
odbc-size-check-container  | Starting packet capture...
odbc-size-check-container  | Running Python script
odbc-size-check-container  | ================================================
odbc-size-check-container  | CSV size: 5.28 MB
odbc-size-check-container  | ================================================
odbc-size-check-container  | Python script finished. Allowing final packets to arrive...
odbc-size-check-container  | Stopping packet capture...
odbc-size-check-container  | Packet capture stopped.
odbc-size-check-container  | Capture complete: /tmp/all_traffic.pcap
odbc-size-check-container  | 
odbc-size-check-container  | Analyzing captured packets...
odbc-size-check-container  | Sent:     7.05 kB
odbc-size-check-container  | Received: 348.29 kB
odbc-size-check-container  | Total:    355.35 kB
```

#### Key Metrics Explained:

- **CSV size (5.28 MB)**: The actual size of the data received - this is how much storage space the data would require if saved
- **Received (348.29 kB)**: The actual network payload size - how much data was transmitted over the network
- **Sent (7.05 kB)**: The size of the request sent to the server

#### Compression Analysis:

- **If data is uncompressed**: The "Received" size should approximately match the "CSV size"
- **If data is compressed**: The "Received" size will be significantly lower than the "CSV size"

In the example above, 5.28 MB of data was compressed to 348.29 kB for network transmission - a compression ratio of approximately 15:1, indicating the data is indeed compressed.

## Configuration

The project uses environment variables for configuration, making it easy to:
- Change credentials without rebuilding the container
- Test different service bindings and entities
- Maintain security by keeping sensitive data out of the codebase

## Container Details

- **Base Image**: Ubuntu 22.04 LTS (x86_64)
- **Python Version**: Python 3.x
- **Key Dependencies**:
  - pandas
  - pyodbc
  - python-dotenv
  - unixodbc