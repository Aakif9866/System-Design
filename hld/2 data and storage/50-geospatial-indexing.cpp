// Geohash encoding + "nearby" search by prefix.
#include <cmath>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

string geohash(double lat, double lon, int precision) {
    const char* base32 = "0123456789bcdefghjkmnpqrstuvwxyz";
    double latLo = -90, latHi = 90, lonLo = -180, lonHi = 180;
    string hash; int bits = 0, ch = 0; bool evenBit = true;
    while (static_cast<int>(hash.size()) < precision) {
        if (evenBit) { double mid = (lonLo + lonHi) / 2; if (lon >= mid) { ch = ch * 2 + 1; lonLo = mid; } else { ch *= 2; lonHi = mid; } }
        else         { double mid = (latLo + latHi) / 2; if (lat >= mid) { ch = ch * 2 + 1; latLo = mid; } else { ch *= 2; latHi = mid; } }
        evenBit = !evenBit;
        if (++bits == 5) { hash += base32[ch]; bits = 0; ch = 0; }
    }
    return hash;
}

double km(double lat1, double lon1, double lat2, double lon2) {     // haversine
    const double R = 6371, rad = M_PI / 180;
    double dLat = (lat2 - lat1) * rad, dLon = (lon2 - lon1) * rad;
    double a = sin(dLat / 2) * sin(dLat / 2) + cos(lat1 * rad) * cos(lat2 * rad) * sin(dLon / 2) * sin(dLon / 2);
    return 2 * R * asin(sqrt(a));
}

struct Place { string name; double lat, lon; };

int main() {
    vector<Place> places = {
        {"Koramangala cafe", 12.9352, 77.6245}, {"HSR Layout dhaba", 12.9116, 77.6474},
        {"Indiranagar pub", 12.9784, 77.6408}, {"Mumbai vada pav", 19.0760, 72.8777},
        {"Whitefield bakery", 12.9698, 77.7500},
    };
    double meLat = 12.9300, meLon = 77.6300;                        // user in Koramangala
    string myCell = geohash(meLat, meLon, 5);
    cout << "my geohash (5 chars ~ 5 km cell): " << myCell << "\n";

    for (int precision : {4, 5}) {
        string prefix = myCell.substr(0, precision);
        cout << "candidates sharing prefix '" << prefix << "':\n";
        for (auto& p : places)
            if (geohash(p.lat, p.lon, precision) == prefix)        // index lookup instead of a full scan
                cout << "  " << p.name << " (" << geohash(p.lat, p.lon, 6) << ") " << km(meLat, meLon, p.lat, p.lon) << " km\n";
    }
    cout << "(a real query also checks the 8 neighbouring cells, then filters by exact distance)\n";
}
