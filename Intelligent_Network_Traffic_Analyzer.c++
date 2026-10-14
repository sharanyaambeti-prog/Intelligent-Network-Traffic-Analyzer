#include <iostream>
#include <windows.h>
#include <iphlpapi.h>

#pragma comment(lib, "iphlpapi.lib")

using namespace std;


// ==================================================
// CLASS 1: NetworkStats
// Stores and collects network statistics
// ==================================================

class NetworkStats
{
private:
    unsigned long long received;
    unsigned long long sent;

    unsigned long long packetsReceived;
    unsigned long long packetsSent;

    unsigned long long errors;

public:

    // Constructor
    NetworkStats()
    {
        received = 0;
        sent = 0;
        packetsReceived = 0;
        packetsSent = 0;
        errors = 0;
    }


    // Collect network statistics
    void read()
    {
        DWORD size = 0;

        GetIfTable(nullptr, &size, FALSE);

        BYTE* data = new BYTE[size];

        PMIB_IFTABLE table =
            (PMIB_IFTABLE)data;

        if (GetIfTable(table, &size, FALSE) == NO_ERROR)
        {
            for (DWORD i = 0;
                 i < table->dwNumEntries;
                 i++)
            {
                received +=
                    table->table[i].dwInOctets;

                sent +=
                    table->table[i].dwOutOctets;

                packetsReceived +=
                    table->table[i].dwInUcastPkts;

                packetsSent +=
                    table->table[i].dwOutUcastPkts;

                errors +=
                    table->table[i].dwInErrors;

                errors +=
                    table->table[i].dwOutErrors;
            }
        }

        delete[] data;
    }


    // Getter functions
    unsigned long long getReceived() const
    {
        return received;
    }

    unsigned long long getSent() const
    {
        return sent;
    }

    unsigned long long getPacketsReceived() const
    {
        return packetsReceived;
    }

    unsigned long long getPacketsSent() const
    {
        return packetsSent;
    }

    unsigned long long getErrors() const
    {
        return errors;
    }
};


// ==================================================
// CLASS 2: NetworkAnalyzer
// Base class for analysis
// ==================================================

class NetworkAnalyzer
{
public:

    // Pure virtual function
    virtual void analyze(
        NetworkStats start,
        NetworkStats finish,
        double time) = 0;

    virtual ~NetworkAnalyzer()
    {
    }
};



// ==================================================
// CLASS 3: TrafficAnalyzer
// Inherits NetworkAnalyzer
// Performs traffic analysis
// ==================================================

class TrafficAnalyzer : public NetworkAnalyzer
{
private:
    double highestRate;
    int highestMeasurement;

    double lastRate;

public:

    // Constructor
    TrafficAnalyzer()
    {
        highestRate = 0;
        highestMeasurement = 0;
        lastRate = 0;
    }


    // Overriding base class function
    void analyze(
        NetworkStats start,
        NetworkStats finish,
        double time) override
    {
        // ------------------------------------------
        // Calculate transferred data
        // ------------------------------------------

        unsigned long long received =
            finish.getReceived() -
            start.getReceived();

        unsigned long long sent =
            finish.getSent() -
            start.getSent();


        // ------------------------------------------
        // Calculate packets
        // ------------------------------------------

        unsigned long long packetsReceived =
            finish.getPacketsReceived() -
            start.getPacketsReceived();

        unsigned long long packetsSent =
            finish.getPacketsSent() -
            start.getPacketsSent();

        unsigned long long totalPackets =
            packetsReceived + packetsSent;


        // ------------------------------------------
        // Calculate errors
        // ------------------------------------------

        unsigned long long errors =
            finish.getErrors() -
            start.getErrors();


        // ------------------------------------------
        // Calculate rates
        // ------------------------------------------

        double receiveRate =
            received / time;

        double sendRate =
            sent / time;

        double totalRate =
            receiveRate + sendRate;

        lastRate = totalRate;


        // ------------------------------------------
        // Peak traffic
        // ------------------------------------------

        static int measurementNumber = 0;

        measurementNumber++;

        if (totalRate > highestRate)
        {
            highestRate = totalRate;
            highestMeasurement =
                measurementNumber;
        }


        // ==========================================
        // TRAFFIC ANALYSIS
        // ==========================================

        cout << "\n----------------------------------------\n";
        cout << "           TRAFFIC ANALYSIS\n";
        cout << "----------------------------------------\n\n";


        cout << "Data Received    : "
             << received / 1024.0 / 1024.0
             << " MB\n";


        cout << "Data Transmitted : "
             << sent / 1024.0 / 1024.0
             << " MB\n\n";


        cout << "Receive Rate     : "
             << receiveRate / 1024.0 / 1024.0
             << " MB/s\n";


        cout << "Transmit Rate    : "
             << sendRate / 1024.0 / 1024.0
             << " MB/s\n\n";


        cout << "Packets Received : "
             << packetsReceived << "\n";


        cout << "Packets Sent     : "
             << packetsSent << "\n";


        cout << "Packet Errors    : "
             << errors << "\n";


        // ==========================================
        // INTELLIGENT ANALYSIS
        // ==========================================

        cout << "\n----------------------------------------\n";
        cout << "           INTELLIGENT ANALYSIS\n";
        cout << "----------------------------------------\n\n";


        // Traffic Level

        if (totalRate < 100000)
        {
            cout << "Traffic Level    : LOW\n";
        }
        else if (totalRate < 5000000)
        {
            cout << "Traffic Level    : NORMAL\n";
        }
        else
        {
            cout << "Traffic Level    : HIGH\n";
        }


        // Traffic Direction

       if (totalPackets == 0 && received == 0 && sent == 0)
        {
           cout << "Traffic Direction: NO TRAFFIC\n";
        }
        else if (totalPackets == 0)
        {
        cout << "Traffic Direction: LOW ACTIVITY\n";
        }
        else if (receiveRate > sendRate * 1.5)
        {
            cout << "Traffic Direction: DOWNLOAD HEAVY\n";
        }
        else if (sendRate > receiveRate * 1.5)
        {
            cout << "Traffic Direction: UPLOAD HEAVY\n";
        }
        else
        {
            cout << "Traffic Direction: BALANCED\n";
        }


        // Packet Status

        if (errors == 0)
        {
            cout << "Packet Status    : GOOD\n";
        }
        else
        {
            cout << "Packet Status    : ERRORS DETECTED\n";
        }


        // Network Activity

        if (totalPackets > 0)
        {
            cout << "Network Activity : ACTIVE\n";
        }
        else
        {
            cout << "Network Activity : NO ACTIVITY\n";
        }


        // Warning

        if (errors > 0 &&
            totalRate >= 5000000)
        {
            cout << "Warning          : "
                 << "HIGH TRAFFIC WITH ERRORS\n";
        }
        else if (errors > 0)
        {
            cout << "Warning          : "
                 << "PACKET ERRORS DETECTED\n";
        }
        else if (totalRate >= 5000000)
        {
            cout << "Warning          : "
                 << "HIGH TRAFFIC DETECTED\n";
        }
        else
        {
            cout << "Warning          : NONE\n";
        }


        // Overall condition

        if (errors > 0 ||
            totalRate >= 5000000)
        {
            cout << "Overall Condition: "
                 << "NEEDS ATTENTION\n";
        }
        else
        {
            cout << "Overall Condition: NORMAL\n";
        }


        cout << "\n----------------------------------------\n";
    }


    double getHighestRate() const
    {
        return highestRate;
    }


    int getHighestMeasurement() const
    {
        return highestMeasurement;
    }


    double getLastRate() const
    {
        return lastRate;
    }
};


// ==================================================
// CLASS 4: ReportGenerator
// Generates the final report
// ==================================================

class ReportGenerator
{
private:
    TrafficAnalyzer* analyzer;

public:

    // Constructor
    ReportGenerator(TrafficAnalyzer* a)
    {
        analyzer = a;
    }


    // Generate final report
    void generateReport(int measurements)
    {
        cout << "\n\n========================================\n";
        cout << "           FINAL REPORT\n";
        cout << "========================================\n\n";


        cout << "Measurements Completed : "
             << measurements << "\n";


        cout << "Peak Measurement       : "
             << analyzer->getHighestMeasurement()
             << "\n";


        cout << "Peak Traffic Rate      : "
             << analyzer->getHighestRate()
                    / 1024.0 / 1024.0
             << " MB/s\n";


        // Overall traffic level

        double peakRate =
            analyzer->getHighestRate();

        if (peakRate < 100000)
        {
            cout << "Overall Traffic Level  : LOW\n";
        }
        else if (peakRate < 5000000)
        {
            cout << "Overall Traffic Level  : NORMAL\n";
        }
        else
        {
            cout << "Overall Traffic Level  : HIGH\n";
        }


        cout << "\n========================================\n";
        cout << "        Analysis completed.\n";
        cout << "========================================\n";
    }
};


// ==================================================
// MAIN FUNCTION
// ==================================================

int main()
{
    cout << "========================================\n";
    cout << "    INTELLIGENT NETWORK TRAFFIC\n";
    cout << "           ANALYZER\n";
    cout << "          Using OOP in C++\n";
    cout << "========================================\n\n";


    cout << "Starting network monitoring...\n";


    // Create TrafficAnalyzer object

    TrafficAnalyzer analyzer;


    // Perform 3 measurements

    for (int i = 1; i <= 3; i++)
    {
        cout << "\n\n========== MEASUREMENT "
             << i
             << " ==========\n";


        cout << "\nCollecting network data...\n";


        // Starting network values

        NetworkStats start;

        start.read();


        // Wait for 5 seconds

        Sleep(5000);


        // Ending network values

        NetworkStats finish;

        finish.read();


        // Analyze the measurement

        analyzer.analyze(
            start,
            finish,
            5.0);
    }


    // Create ReportGenerator object
    // Composition: report uses analyzer

    ReportGenerator report(&analyzer);


    // Generate final report

    report.generateReport(3);


    return 0;
}
