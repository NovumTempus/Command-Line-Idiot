#ifndef MAETHFUNC_H
#define MAETHFUNC_H

#include <vector>

namespace maethfunc{

    //inp2d, trigmode, mode2rad and rad2mode remain in main.cpp

    namespace alg {

        long double add(const std::vector<long double>& inpnums);

        long double multiply(const std::vector<long double>& inpnums);

        long double subtract(const std::vector<long double>& inpnums);

        long double divide(const std::vector<long double>& inpnums);

        long double lr_exponent(const std::vector<long double>& inpnums);

        long double trad_rl_exponent(const std::vector<long double>& inpnums);

    }

    namespace trig {

        long double o_sin(const std::vector<long double>& inp);

        long double o_cos(const std::vector<long double>& inp);

        long double o_tan(const std::vector<long double>& inp);

        long double o_cot(const std::vector<long double>& inp);

        long double o_sec(const std::vector<long double>& inp);

        long double o_csc(const std::vector<long double>& inp);

        long double o_pth(const std::vector<long double>& inp);
        
        long double o_arcsin(const std::vector<long double>& inp);

        long double o_arccos(const std::vector<long double>& inp);

        long double o_arctan(const std::vector<long double>& inp);

        long double o_arcsec(const std::vector<long double>& inp);

        long double o_arccsc(const std::vector<long double>& inp);

        long double o_arccot(const std::vector<long double>& inp);

    }

    namespace log {

        long double o_logn(const std::vector<long double>& inp);

        long double o_logb(const std::vector<long double>& inp);

        long double o_logd(const std::vector<long double>& inp);

        long double o_logx(const std::vector<long double>& inp);

    }

    namespace hyperb {

        long double o_sinh(const std::vector<long double>& inp);

        long double o_cosh(const std::vector<long double>& inp);

        long double o_tanh(const std::vector<long double>& inp);

        long double o_tanh(const std::vector<long double>& inp);

        long double o_sech(const std::vector<long double>& inp);

        long double o_csc(const std::vector<long double>& inp);

        long double o_arcsinh(const std::vector<long double>& inp);
    }

}

#endif