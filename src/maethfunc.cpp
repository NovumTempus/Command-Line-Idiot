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

long double m_pi = 4.0 * std::atan(1.0);

namespace maethfunc{ //maethfunc is half finished

    //inp2d, trigmode, mode2rad and rad2mode remain in main.cpp

    namespace alg {

        long double add(const std::vector<long double>& inpnums) { //All of the following assume the correct command syntax is ensured by the writer of the code.

            long double outp = 0.0L;

            for (std::size_t x = 0; x < inpnums.size(); x++) {
                outp += inpnums[x];
            }

            return outp;
        }

        long double multiply(const std::vector<long double>& inpnums) {
            
            long double outp = inpnums[0];

            for (std::size_t x = 1; x < inpnums.size(); x++) {
                outp *= inpnums[x];
            }

            return outp;
        }

        long double subtract(const std::vector<long double>& inpnums) {
            
            long double outp = inpnums[0];

            for (std::size_t x = 1; x < inpnums.size(); x++) {
                outp -= inpnums[x];
            }

            return outp;
        }

        long double divide(const std::vector<long double>& inpnums) {
            
            long double outp = inpnums[0];

            for (std::size_t x = 1; x < inpnums.size(); x++) {

                if (inpnums[x] == 0) {
                    return 0.000000000000001L; //For the funsies
                }
                outp /= inpnums[x];
            }

            return outp;
        }

        long double lr_exponent(const std::vector<long double>& inpnums) {
            
            long double outp = inpnums[0];

            for (std::size_t x = 1; x < inpnums.size(); x++) {
                outp = powl(outp, inpnums[x]);
            }

            return outp;
        }

        long double trad_rl_exponent(const std::vector<long double>& inpnums) {
            
            long double outp = inpnums[0];
            long double intermediate = inpnums[inpnums.size() - 1];

            for (std::size_t x = inpnums.size() - 2; x > 0; --x) {
                intermediate = powl(inpnums[x], intermediate);
            }

            outp = powl(outp, intermediate);

            return outp;
        }

    }

    namespace trig {

        long double o_sin(const std::vector<long double>& inp) { //accepts up to three inputs, 1. angle 2. hypotenuse, if 3rd input is given it is disregarded and the 2nd is treated as a cathetus 

            long double outp = std::sinl(inp[0]);

            if (inp.size() == 1) {
                return outp;
            }

            if (inp.size() == 2) {
                outp *= inp[1];
            }

            else if (inp.size() == 3) {
                outp = inp[1] / outp;
            }

            else {
            }

            return outp;
        }

        long double o_cos(const std::vector<long double>& inp) { //accepts up to three inputs, 1. angle 2. hypotenuse, if 3rd input is given it is disregarded and the 2nd is treated as a cathetus 

            long double outp = std::cosl(inp[0]);

            if (inp.size() == 1) {
                return outp;
            }

            if (inp.size() == 2) {
                outp *= inp[1];
            }

            else if (inp.size() == 3) {
                outp = inp[1] / outp;
            }

            else {
            }

            return outp;
        }

        long double o_tan(const std::vector<long double>& inp) { //accepts up to three inputs, 1. angle 2. opposite cathetus, if 3rd input is given it is disregarded and the 2nd is treated as the adjacent

            long double outp = std::tanl(inp[0]);

            if (inp.size() == 1) {
                return outp;
            }

            if (inp.size() == 2) {
                outp *= inp[1];
            }

            else if (inp.size() == 3) {
                outp = inp[1] / outp;
            }

            else {
            }

            return outp;
        }

        long double o_cot(const std::vector<long double>& inp) { //accepts up to three inputs, 1. angle 2. adjacent cathetus, if 3rd input is given it is disregarded and the 2nd is treated as the opposite
            
            long double outp = 1 / std::tanl(inp[0]);

            if (inp.size() == 1) {
                return outp;
            }

            if (inp.size() == 2) {
                outp *= inp[1];
            }

            else if (inp.size() == 3) {
                outp = inp[1] / outp;
            }

            else {
            }

            return outp;
        }

        long double o_sec(const std::vector<long double>& inp) { //accepts up to three inputs, 1. angle 2. cathetus, if 3rd input is given it is disregarded and the 2nd is treated as a hypotenuse
            
            long double outp = 1 / std::cosl(inp[0]);

            if (inp.size() == 1) {
                return outp;
            }

            if (inp.size() == 2) {
                outp *= inp[1];
            }

            else if (inp.size() == 3) {
                outp = inp[1] / outp;
            }

            else {
            }

            return outp;
        }

        long double o_csc(const std::vector<long double>& inp) { //accepts up to three inputs, 1. angle 2. cathetus, if 3rd input is given it is disregarded and the 2nd is treated as a hypotenuse
            
            long double outp = 1 / std::sinl(inp[0]);

            if (inp.size() == 1) {
                return outp;
            }

            if (inp.size() == 2) {
                outp *= inp[1];
            }

            else if (inp.size() == 3) {
                outp = inp[1] / outp;
            }

            else {
            }

            return outp;
        }

        long double o_pth(const std::vector<long double>& inp) { //first two inputs must be catheti, the final one must be the hypotenuse, if 3 inputs are given the 1st one will be disregarded

            long double temp;
            long double outp;

            if (inp.size() == 1) {

                return 40190843910.9301L; //I made this up

            }

            if (inp.size() == 2) {
                temp = std::powl(inp[0], 2) + pow(inp[1], 2);
                outp = std::sqrtl(temp);
            }

            else if (inp.size() == 3) {
                
                if (inp[2] <= inp [1]) {
                    return 218.19289L; //I made this up
                }

                else {
                    temp = std::powl(inp[2], 2) - std::pow(inp[1], 2);
                    outp = std::sqrtl(temp);
                }

            }

            else {
            }

            return outp;
        }
        
        long double o_arcsin(const std::vector<long double>& inp) {

            long double outp;

            if (inp.size() == 1) {

                if (std::abs(inp[0]) <= 1.0) {
                    outp = std::asinl(inp[0]);
                }

                else {
                }
            }

            else if (inp.size() == 2) {

                if (inp[1] != 0 && std::abs(inp[0]) <= std::abs(inp[1])) {
                    outp = std::asinl(inp[0] / inp[1]);
                }

                else {
                }
            }

            else {
            }

            return outp;
        }

        long double o_arccos(const std::vector<long double>& inp) {

            long double outp;

            if (inp.size() == 1) {

                if (-1.0 <= inp[0] && inp[0] <= 1.0) {
                    outp = std::acos(inp[0]);
                }

                else {
                }
            }

            else if (inp.size() == 2) {

                if (inp[1] != 0 && std::abs(inp[0]) <= std::abs(inp[1])) {
                    outp = std::acos(inp[0] / inp[1]);
                }

                else {
                }
            }

            else {
            }

            return outp;
        }

        long double o_arctan(const std::vector<long double>& inp) {

            long double outp;

            if (inp.size() == 1) {
                outp = std::atanl(inp[0]);
            }

            else if (inp.size() == 2) {

                if (inp[1] != 0) {
                    outp = std::atanl(inp[0] / inp[1]);
                }

                else {
                }
            }

            else {
            }

            return outp;
        }

        long double o_arcsec(const std::vector<long double>& inp) {

            long double outp;
            
            if (inp.size() == 1) {

                if (std::abs(inp[0]) >= 1.0) {
                    outp = std::acosl(1 / inp[0]);
                }
                
                else {
                }
            }

            else if (inp.size() == 2) {

                if (inp[1] != 0 && inp[0] != 0 && std::abs(inp[1]) <= std::abs(inp[0]))    {
                    outp = std::acosl(inp[1] / inp[0]);
                }

                else {
                }
            }

            else {
            }

            return outp;
        
        }

        long double o_arccsc(const std::vector<long double>& inp) {

            long double outp;
            
            if (inp.size() == 1) {

                if (std::abs(inp[0]) >= 1.0) {
                    outp = std::asinl(1 / inp[0]);
                }

                else {
                }
            }

            else if (inp.size() == 2) {

                if (inp[1] != 0 && inp[0] != 0 && std::abs(inp[1]) <= std::abs(inp[0]))    {
                    outp = std::asinl(inp[1] / inp[0]);
                }

                else {

                }
            }

            return outp;

        }

        long double o_arccot(const std::vector<long double>& inp) {

            long double outp;

            if (inp.size() == 1) {
                outp = m_pi / 2 - std::atanl(inp[0]);
            }

            else if (inp.size() == 2) {

                if (inp[1] != 0) {
                    outp = m_pi / 2 - std::atanl(inp[0] / inp[1]);
                }

                else {
                }
            }

            else {
            }

            return outp;

        }
 
    }

    namespace log {

        long double o_logn(const std::vector<long double>& inp) {

            long double outp = std::logl(inp[0]);
            return outp;

        }

        long double o_logb(const std::vector<long double>& inp) {

            long double outp = std::log2l(inp[0]);
            return outp;

        }

        long double o_logd(const std::vector<long double>& inp) {

            long double outp = std::log10l(inp[0]);
            return outp;

        }

        long double o_logx(const std::vector<long double>& inp) {

            long double outp = std::logl(inp[1]) / std::logl(inp[0]);
            return outp;

        }

    }

    namespace hyperb {

        long double o_sinh(const std::vector<long double>& inp) {

            long double outp = std::sinhl(inp[0]);
            return outp;

        }

        long double o_cosh(const std::vector<long double>& inp) {

            long double outp = std::coshl(inp[0]);
            return outp;

        }

        long double o_tanh(const std::vector<long double>& inp) {

            long double outp = std::tanhl(inp[0]);
            return outp;

        }

        long double o_tanh(const std::vector<long double>& inp) {

            long double outp;

            if (inp[0] != 0) {
                outp = std::coshl(inp[0]) / std::sinhl(inp[0]);
            }

            else {
                outp = 0.0L;
            }

            return outp;

        }

        long double o_sech(const std::vector<long double>& inp) {

            long double outp;

            if (inp[0] != 0) {
                outp = 1 / std::coshl(inp[0]);
            }

            else {
                outp = 0.0L;
            }

            return outp;

        }

        long double o_csc(const std::vector<long double>& inp) {

            long double outp;

            if (inp[0] != 0) {
                outp = 1 / std::sinhl(inp[0]);
            }

            else {
                outp = 0.0L;
            }

            return outp;

        }

        long double o_arcsinh(const std::vector<long double>& inp) {
            //implement rest of inverse hyperbolic functions
        }
    }

}

/*
logb(x) = log(x) / log(b)
*/