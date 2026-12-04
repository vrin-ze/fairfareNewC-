// ============================================================
// FairFare - C++ fare engine for the website
// Compiled to WebAssembly with Emscripten, then called by index4_cpp.html
//
// C++ concepts applied:
//   * if / else if -> passenger type and discounts (computeFare)
//   * function     -> computeFare()
//   * loop         -> builds the fare table rows (getFareTableHTML)
// ============================================================

#include <cmath>
#include <cstdio>
#include <string>

#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#else
#define EMSCRIPTEN_KEEPALIVE
#endif

namespace {

constexpr int kMinKm = 1;
constexpr int kMaxKm = 50;
constexpr int kBaseKm = 4;
constexpr double kBaseFare = 14.00;
constexpr double kRatePerKm = 2.00;
constexpr double kDiscountRate = 0.80;

int clampKm(int km) {
    if (km < kMinKm) {
        return kMinKm;
    }
    if (km > kMaxKm) {
        return kMaxKm;
    }
    return km;
}

double calculateRegularFare(int km) {
    if (km <= kBaseKm) {
        return kBaseFare;
    }
    return kBaseFare + (km - kBaseKm) * kRatePerKm;
}

double calculateDiscountFare(int km) {
    double discounted = calculateRegularFare(km) * kDiscountRate;
    return std::round(discounted * 4.0) / 4.0;
}

}
extern "C" {

EMSCRIPTEN_KEEPALIVE
double computeFare(int km, int passengerType) {
    km = clampKm(km);

    if (passengerType == 1) {
        return calculateRegularFare(km);
    } else if (passengerType >= 2 && passengerType <= 4) {
        return calculateDiscountFare(km);
    } else {
        return 0.0;
    }
}

EMSCRIPTEN_KEEPALIVE
const char* getFareTableHTML() {
    static std::string html;
    html.clear();

    for (int km = kMinKm; km <= kMaxKm; km++) {
        char row[400];
        std::snprintf(
            row,
            sizeof(row),
            "<tr class=\"matrix-row\" data-km=\"%d\">"
            "<td><strong>%d km</strong></td>"
            "<td>&#8369;%.2f</td>"
            "<td class=\"text-success fw-semibold\">&#8369;%.2f</td>"
            "</tr>",
            km,
            km,
            computeFare(km, 1),
            computeFare(km, 2)
        );
        html += row;
    }

    return html.c_str();
}

}  // extern "C"
