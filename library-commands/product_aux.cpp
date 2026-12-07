#include "product_aux.h"
int product(ApplicationData& app_data){
    double a = app_data.getDouble("Factor 1? ");
    double b = app_data.getDouble("Factor 2? ");
    double c = a*b;
    app_data.getOutputStream() << "Product: " << c << '\n';
    if (c == 0.0){
        return 0;
    } else if (c > 0.0){
        return 2;
    } else if (c<0.0) {
        return 1;
    }
    return 0;
}