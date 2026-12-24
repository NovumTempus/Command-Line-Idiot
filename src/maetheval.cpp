#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <thread>
#include <cctype>
#include <fstream>
#include <filesystem>
#include <cmath>
#include <array>
#include <algorithm>
#include <iomanip>

#include "maethfunc.h"
#include "maetheval.h"

namespace maetheval {

    std::vector<std::string> numeric = {"0", "1", "2", "3", "4", "5", "6", "7", "8", "9"};
    
    namespace l {

        bool isin(const std::string& x, const std::vector<std::string>& checkdis) {
            return std::find(checkdis.cbegin(), checkdis.cend(), x) != checkdis.cend();
        }

    }

    long double eval(const std::vector<std::string>& in) {
        //planned, Helene is too busy with other stuff rn, but she cannot run away from this
        
        std::string tempstr;
        std::string tempstr2 = "";
        std::string previouschar = "";
        std::string temptype;
        std::vector<std::string> tempvector;

        for (std::string x : in) {

            for (std::size_t y = 0 ; y < x.size() ; y ++) {

                tempstr = x[y];

                if (l::isin(tempstr, numeric)) {
                    tempstr2 = tempstr2 + tempstr;
                }

                else if (l::isin(tempstr, {",", "."})) {
                    tempstr2 = tempstr2 + ".";
                }
            }

        }
    }

}