// ============================================================
// FairFare - C++ fare engine for the website
// Compiled to WebAssembly with Emscripten, then called by index4_cpp.html
//
// C++ concepts applied:
//   * if / else if -> passenger type and discounts (computeFare)
//   * function     -> computeFare()
//   * loop         -> builds the fare table rows (getFareTableHTML)
// ============================================================

#include <cstdio>
#include <string>

#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#else
#define EMSCRIPTEN_KEEPALIVE   // lets you also test it with normal g++
#endif

// Fare tables (same values as the website). Index = km (1..50).
static const double regularFare[51] = {
    0,
    14.00, 14.00, 14.00, 14.00, 16.00,
    18.00, 20.00, 22.00, 24.00, 26.00,
    28.00, 30.00, 32.00, 34.00, 36.00,
    38.00, 40.00, 42.00, 44.00, 46.00,
    48.00, 50.00, 52.00, 54.00, 56.00,
    58.00, 60.00, 62.00, 64.00, 66.00,
    68.00, 70.00, 72.00, 74.00, 76.00,
    78.00, 80.00, 82.00, 84.00, 86.00,
    88.00, 90.00, 92.00, 94.00, 96.00,
    98.00, 100.00, 102.00, 104.00, 106.00};

static const double discountFare[51] = {
    0,
    11.25, 11.25, 11.25, 11.25, 12.75,
    14.50, 16.00, 17.50, 19.25, 20.75,
    22.50, 24.00, 25.50, 27.25, 28.75,
    30.50, 32.00, 33.50, 35.25, 36.75,
    38.50, 40.00, 41.50, 43.25, 44.75,
    46.50, 48.00, 49.50, 51.25, 52.75,
    54.50, 56.00, 57.50, 59.25, 60.75,
    62.50, 64.00, 65.50, 67.25, 68.75,
    70.50, 72.00, 73.50, 75.25, 76.75,
    78.50, 80.00, 81.50, 83.25, 84.75};

extern "C" {

// Fare for ONE passenger.
// passengerType: 1 = Regular, 2 = Student, 3 = Senior Citizen, 4 = PWD
EMSCRIPTEN_KEEPALIVE
double computeFare(int km, int passengerType) {
    // Keep the distance tier between 1 and 50 km
    if (km < 1) {
        km = 1;
    } else if (km > 50) {
        km = 50;
    }

    // if / else if for passenger type and discounts
    if (passengerType == 1) {
        return regularFare[km];      // Regular: no discount
    } else if (passengerType == 2) {
        return discountFare[km];     // Student: 20% off
    } else if (passengerType == 3) {
        return discountFare[km];     // Senior Citizen: 20% off
    } else if (passengerType == 4) {
        return discountFare[km];     // PWD: 20% off
    } else {
        return 0;                    // unknown passenger type
    }
}

// Loop that builds the fare table (1 to 50 km) as HTML table rows
EMSCRIPTEN_KEEPALIVE
const char *getFareTableHTML() {
    static std::string html;
    html.clear();

    for (int km = 1; km <= 50; km++) {
        char row[400];
        snprintf(row, sizeof(row),
                 "<tr class=\"matrix-row\" data-km=\"%d\">"
                 "<td><strong>%d km</strong></td>"
                 "<td>&#8369;%.2f</td>"
                 "<td class=\"text-success fw-semibold\">&#8369;%.2f</td>"
                 "</tr>",
                 km, km, computeFare(km, 1), computeFare(km, 2));
        html += row;
    }
    return html.c_str();
}

}  // extern "C"
