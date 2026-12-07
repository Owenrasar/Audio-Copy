#include "difference_aux.h"
int difference(ApplicationData& app_data){
    double a = app_data.getDouble("Minuend? ");
    double b = app_data.getDouble("Subtrahend? ");
    double c = a-b;
    app_data.getOutputStream() << "Difference " << c << '\n';
    if (c == 0.0){
        return 0;
    } else if (c > 0.0){
        return 2;
    } else if (c<0.0) {
        return 1;
    }
    
    return 0;
}