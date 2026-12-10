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
/*
#include <termios.h>
#include <unistd.h>
*/
#define ABR_GETCURTIME() (std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count())

/*
This is in no way an idiot-proof program, it is for use by people who kind of know what they are doing, and seeing as this is the Command Line Idiot you should not expect the behaviour you want to have
*/

#if true //small reality check, if true is false... idek
    #ifdef _WIN32

        #include <windows.h>

        long long g_st_sb = GetTickCount64();

    #elif __APPLE__

        #include <mach-o/dyld.h>
        #include <mach/mach_time.h>
        #include <cstdint>

        long long g_st_sb = [] {

            mach_timebase_info_data_t info{};
            mach_timebase_info(&info);

            uint64_t ticks = mach_continuous_time();

            return static_cast<long long>(static_cast<long double>(ticks) * info.numer / info.denom / 1'000'000

            );
        }();

    #elif __linux__

        #include <unistd.h>
        #include <time.h>

        long long g_st_sb = [] {

            timespec ts{};
            clock_gettime(CLOCK_BOOTTIME, &ts);
            return ts.tv_sec * 1000LL + ts.tv_nsec / 1'000'000;

        }();

    #endif
#endif

long long g_startuptime = ABR_GETCURTIME();

unsigned int g_uns_seed = static_cast<unsigned int>(g_st_sb) * static_cast<unsigned int>(g_startuptime);

int g_seed = g_uns_seed;

namespace fs = std::filesystem;

fs::path get_dir() {

    #ifdef _WIN32

        wchar_t buf[MAX_PATH];
        GetModuleFileNameW(nullptr, buf, MAX_PATH);

        return fs::path(buf).parent_path();

    #elif __APPLE__

        char buf[4096];
        uint32_t size = sizeof(buf);
        _NSGetExecutablePath(buf, &size);
        char resolved[4096];
        realpath(buf, resolved);

        return fs::path(resolved).parent_path();

    #elif __linux__

        char buf[4096];
        ssize_t len = readlink("/proc/self/exe", buf, sizeof(buf) - 1);
        buf[len] = '\0';

        return fs::path(buf).parent_path();

    #endif

};   

fs::path g_path = get_dir();
std::string g_activefile = "out.txt";

fs::path g_logdir = g_path / "clidiot" / "logs";
std::string g_errlog = "EWLOG--" + std::to_string(g_startuptime) + ".log";
std::string g_cmdlog = "CLOG" + std::to_string(g_startuptime) + ".log";

bool g_ewlogenable = false;
bool g_cmdlogenable = false;

bool g_run = true;
int g_cmdcount = 0;
int g_whycount = 0;
bool g_whycountup = true;
int g_ciscount = 0;

std::string g_currentinput;
std::string g_currentcmd;
std::vector<std::string> g_currentargs;

std::string g_trigmode = "rad"; //Default mode for trigonometry
double g_pi = 4.0 * std::atan(1.0);
std::array<double, 256> maeth_storreg{};

/*
std::vector<std::string> g_cmdbuffer{};
*/

std::vector<std::string> split(const std::string& s) { //Function def. I guess.

    std::vector<std::string> out; //Return this eventually.
    std::string that_string;
    
    char qchar = 0; //That's not a quote character.
    bool skip = false; //Skip a backslash.

    for (char c : s) {

        if (skip) {
            skip = false;
            that_string += c;
        } 
        
        else if (c == '\\') {
            skip = true;
        } 
        
        else if (!qchar && (c == '"' || c == '\'')) { 
            qchar = c;
        } 
        
        else if (qchar && c == qchar) {
            qchar = 0;
        } 
        
        else if (!qchar && std::isspace(c)) {

            if (!that_string.empty()) {
                out.push_back(that_string);
                that_string.clear();
            }
            
        } 
        
        else {
            that_string += c;
        }

    }

    if (!that_string.empty()) {
        out.push_back(that_string); //Most of this is magic that I do not quite understand yet, I try to, I get the basic idea, which is why I can do this.
    }

    skip = false;
    qchar = 0; //Straight up just wasted two lines, hey, I know that I do not need it, but I have a feeling that future me is not fully idiot proof.
    return out;

};

namespace necessary_functions {
    
    void on_startup() {
        
        #ifdef _WIN32
            HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
            DWORD mode;
            if (GetConsoleMode(h, &mode)) {
                SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING | ENABLE_PROCESSED_OUTPUT);
            }
            SetConsoleOutputCP(437);
        #endif

        std::cout << "\033[3J\033c";
        std::cout << "\033[1m" << "Welcome to uh... The Command Line Idiot.";
        std::cout << "\033[0m\033[3m\n" << "Only really use this if you want to, I mean, it's going to be fine, trust me.";
        std::cout << "\033[0m\n\n" << "Now uh, I am not responsible for anything that goes wrong with this";
        std::this_thread::sleep_for(std::chrono::milliseconds(40));
        std::cout << "\033[3J\033c";

    }

    namespace log {
        
        void logging(const std::string& type, const std::string& option) {

            if (type == "error" || type == "ew" || type == "ewlog" || type == "warning" || type == "err" || type == "e") {

                if (option == "true" || option == "enable" || option == "yes" || option == "nont" || option == "y" || option == "t" || option == "1") {

                    g_ewlogenable = true;
                    
                    if (!fs::exists(g_logdir)) {
                        fs::create_directories(g_logdir);
                    }

                    if (!fs::exists(g_logdir / g_errlog)) {

                        std::ofstream file (g_logdir / g_errlog);
                        file << "***The time stamps are in milliseconds since some epoch,*** \n***I am not responsible for any confusion following that,*** \n\n\t\t yroeu wlecmo" << "\n\n\n";
                        file.close();

                    }

                }

                else {
                    g_ewlogenable = false;
                }

            }

            if (type == "cmd" || type == "command" || type == "c" || type == "cmdlog") {

                if (option == "true" || option == "enable" || option == "yes" || option == "nont" || option == "y" || option == "t" || option == "1") {

                    g_cmdlogenable = true;
                    
                    if (!fs::exists(g_logdir)) {
                        fs::create_directories(g_logdir);
                    }

                    if (!fs::exists(g_logdir / g_errlog)) {

                        std::ofstream file (g_logdir / g_errlog);
                        file << "***The time stamps are in milliseconds since some epoch,*** \n***I am not responsible for any confusion following that,*** \n\n\t\t yroeu wlecmo" << "\n\n\n";
                        file.close();

                    }

                }

                else {
                    g_cmdlogenable = false;
                }

            }

        }

        void ewlog(const std::string& severity, const std::string& input, const std::string& command, const std::vector<std::string>& arguments, const std::vector<std::string>& other_info) {
            
            if (!g_ewlogenable) {
                return;
            }

            std::ofstream file (g_logdir / g_errlog);

            file << "[" << ABR_GETCURTIME() << "]" << "\t" << severity <<":\tDetails:\n\n";
            file << "\tUSER INPUT:\t" << input << "\n\n\n";
            file << "\tCommand used:\t" << command << "\n\n";
            file << "\tArguments:\t";

            if (arguments.size() != 0) {

                for (std::size_t x = 0; x < arguments.size(); x++) {
                    file << "\n\t\t" << x << "\t" << arguments[x];
                }

                file << "\n\n";

            }

            else {
                file << "None provided.\n\n";
            }

            file << "\tOther Information:\t";

            if (other_info.size() != 0) {

                for (std::size_t x = 0; x < other_info.size(); x++) {
                    file << "\n\t\t" << x << "\t" << other_info[x];
                }

                file << "\n\n";

            }

            else {
                file << "None provided.\n\n";
            }

            file << "\t[ENTRY END]\n\n";
            file.close();

        }

        void cmdlog() {

            if (g_cmdlogenable) {

                std::ofstream file (g_logdir / g_cmdlog);
                file << "\n[" << ABR_GETCURTIME() << "]:\t" << g_currentinput;

            }

        }

    }

    namespace str {
        bool isin(const std::string& x, const std::vector<std::string>& checkdis) {
            return std::find(checkdis.cbegin(), checkdis.cend(), x) != checkdis.cend();
        }
    }

}

namespace nf = necessary_functions;

namespace maethfunc{ //maethfunc is half finished

    std::array<std::string, 10> numbers = {"0", "1", "2", "3", "4", "5", "6", "7", "8", "9"};

    std::vector<double> inp2d( const std::vector<std::string>& inpvector) {

        std::vector<double> outptlistwd;
        std::string tempstr;
        int tempint1;
        int maethreg;
        std::string firstchar;

        for (std::size_t x = 2; x < inpvector.size(); x++) { //Command syntax
            
            firstchar = inpvector[x][0];

            if (std::find(numbers.cbegin(), numbers.cend(), firstchar) != numbers.cend()) {
                try {
                    outptlistwd.push_back(std::stod(inpvector[x]));
                }

                catch (const std::logic_error& e) {

                    std::string error = e.what();
                    nf::log::ewlog("ERROR", g_currentinput, g_currentcmd, g_currentargs, {"ERROR:\t" + error});
                    std::vector<double> f = {0.0};
                    return f;

                }
                
            }

            else if (firstchar == "r" || firstchar == "R") {

                tempstr = inpvector[x];
                tempstr.erase(0, 1);

                try {
                    tempint1 = stoi(tempstr);
                    outptlistwd.push_back(maeth_storreg[tempint1]);
                }

                catch (const std::logic_error& e) {

                    std::string error = e.what();
                    nf::log::ewlog("ERROR", g_currentinput, g_currentcmd, g_currentargs, {"ERROR:\t" + error});
                    std::vector<double> f = {0.0};
                    return f;

                }

            }
        }
        return outptlistwd;
    }

    std::vector<double> mode2rad(const std::vector<double>& inpnums) { //full vector of numbers
        
        std::vector<double> outp;

        if (g_trigmode == "rad") {
            outp = inpnums;
        }

        else if (g_trigmode == "grad") {

            for (double d : inpnums) {
                outp.push_back(d * g_pi / 200);
            }

        }

        else if (g_trigmode == "deg") {

            for (double d : inpnums) {
                outp.push_back(d * g_pi / 180);
            }

        }

        else if (g_trigmode == "wrong") {

            for (double d : inpnums) {
                outp.push_back(d * 2 * g_pi / 800.85); //80085 \x3A\x33
            }

        }

        return outp;
    }

    double rad2mode(const double& inp) { //only one number at a time

        double outp;

        if (g_trigmode == "rad") {
            outp = inp;
        }

        else if (g_trigmode == "grad") {
            outp = inp * 200 / g_pi;
        }

        else if (g_trigmode == "deg") {
            outp = inp * 180 / g_pi;
        }

        else if (g_trigmode == "wrong") {
                outp = inp * 800.85 / 2 / g_pi; //80085 \x3A\x33
        }

        return outp;
    }

    namespace alg {

        double add(const std::vector<double>& inpnums) { //All of the following assume the correct command syntax is ensured by the writer of the code.

            double outp = 0.0;

            for (std::size_t x = 0; x < inpnums.size(); x++) {
                outp += inpnums[x];
            }

            return outp;
        }

        double multiply(const std::vector<double>& inpnums) {
            
            double outp = inpnums[0];

            for (std::size_t x = 1; x < inpnums.size(); x++) {
                outp *= inpnums[x];
            }

            return outp;
        }

        double subtract(const std::vector<double>& inpnums) {
            
            double outp = inpnums[0];

            for (std::size_t x = 1; x < inpnums.size(); x++) {
                outp -= inpnums[x];
            }

            return outp;
        }

        double divide(const std::vector<double>& inpnums) {
            
            double outp = inpnums[0];

            for (std::size_t x = 1; x < inpnums.size(); x++) {

                if (inpnums[x] == 0) {
                    return 0.000000000000001; //For the funsies
                }
                outp /= inpnums[x];
            }

            return outp;
        }

        double lr_exponent(const std::vector<double>& inpnums) {
            
            double outp = inpnums[0];

            for (std::size_t x = 1; x < inpnums.size(); x++) {
                outp = pow(outp, inpnums[x]);
            }

            return outp;
        }

        double trad_rl_exponent(const std::vector<double>& inpnums) {
            
            double outp = inpnums[0];
            double intermediate = inpnums[inpnums.size() - 1];

            for (std::size_t x = inpnums.size() - 2; x > 0; --x) {
                intermediate = pow(inpnums[x], intermediate);
            }

            outp = pow(outp, intermediate);

            return outp;
        }

    }

    void trigmode(const std::string& mode) {

        if (mode == "grad" || mode == "gradian" || mode == "gon" || mode == "grade") {
            g_trigmode = "grad";
        }

        else if (mode == "rad" || mode == "radian") {
            g_trigmode = "rad";
        }
        
        else if (mode == "deg" || mode == "degrees") {
            g_trigmode = "deg";
        }

        else {
            g_trigmode = "wrong"; //Do not let them know.
        }

    }

    namespace trig{

        double o_sin(const std::vector<double>& inp) { //accepts up to three inputs, 1. angle 2. hypotenuse, if 3rd input is given it is disregarded and the 2nd is treated as a cathetus 

            double outp = std::sin(inp[0]);

            std::cout << inp[0] << "\n\n" << outp;

            if (inp.size() == 1) {
                std::cout << "here!";
                return outp;
            }

            if (inp.size() == 2) {
                std::cout << "no!";
                outp *= inp[1];
            }

            else if (inp.size() == 3) {
                std::cout << "what!";
                outp = inp[1] / outp;
            }

            else {
                std::cout << "nofneoqnfpeqwngfioqwrngior    ngioq!";
                outp *= g_seed;
                outp /= g_cmdcount*(g_whycount + g_ciscount + 2);
            }

            return outp;
        }

        double o_cos(const std::vector<double>& inp) { //accepts up to three inputs, 1. angle 2. hypotenuse, if 3rd input is given it is disregarded and the 2nd is treated as a cathetus 

            double outp = std::cos(inp[0]);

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
                outp *= g_seed;
                outp /= g_cmdcount*(g_whycount + g_ciscount + 2);
            }

            return outp;
        }

        double o_tan(const std::vector<double>& inp) { //accepts up to three inputs, 1. angle 2. opposite cathetus, if 3rd input is given it is disregarded and the 2nd is treated as the adjacent

            double outp = std::tan(inp[0]);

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
                outp *= g_seed;
                outp /= g_cmdcount*(g_whycount + g_ciscount + 2);
            }

            return outp;
        }

        double o_cot(const std::vector<double>& inp) { //accepts up to three inputs, 1. angle 2. adjacent cathetus, if 3rd input is given it is disregarded and the 2nd is treated as the opposite
            
            double outp = 1 / std::tan(inp[0]);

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
                outp *= g_seed;
                outp /= g_cmdcount*(g_whycount + g_ciscount + 2);
            }

            return outp;
        }

        double o_sec(const std::vector<double>& inp) { //accepts up to three inputs, 1. angle 2. cathetus, if 3rd input is given it is disregarded and the 2nd is treated as a hypotenuse
            
            double outp = 1 / std::cos(inp[0]);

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
                outp *= g_seed;
                outp /= g_cmdcount*(g_whycount + g_ciscount + 2);
            }

            return outp;
        }

        double o_csc(const std::vector<double>& inp) { //accepts up to three inputs, 1. angle 2. cathetus, if 3rd input is given it is disregarded and the 2nd is treated as a hypotenuse
            
            double outp = 1 / std::sin(inp[0]);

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
                outp *= g_seed;
                outp /= g_cmdcount*(g_whycount + g_ciscount + 2);
            }

            return outp;
        }

        double o_pth(const std::vector<double>& inp) { //first two inputs must be catheti, the final one must be the hypotenuse, if 3 inputs are given the 1st one will be disregarded

            double temp;
            double outp;

            if (inp.size() == 1) {

                return 40190843910.9301; //I made this up

            }

            if (inp.size() == 2) {
                temp = std::pow(inp[0], 2) + pow(inp[1], 2);
                outp = std::sqrt(temp);
            }

            else if (inp.size() == 3) {
                
                if (inp[2] <= inp [1]) {
                    return 218.19289; //I made this up
                }

                else {
                    temp = std::pow(inp[2], 2) - std::pow(inp[1], 2);
                    outp = std::sqrt(temp);
                }

            }

            else {

                temp = 1;

                for (std::size_t x = 0; x < inp.size(); x ++) {
                    temp += inp[x];
                    temp /= g_pi;
                }

                outp = temp * g_seed;

            }

            return outp;
        }
        
        double o_arcsin(const std::vector<double>& inp) {

            double outp;

            if (inp.size() == 1) {

                if (std::abs(inp[0]) <= 1.0) {
                    outp = std::asin(inp[0]);
                }

                else if (inp[0] < -1.0) {
                    outp = g_seed * g_cmdcount * g_startuptime * inp[0];
                }

                else {
                    outp = g_seed * g_cmdcount * g_startuptime / inp[0];
                }
            }

            else if (inp.size() == 2) {

                if (inp[1] != 0 && std::abs(inp[0]) <= std::abs(inp[1])) {
                    outp = std::asin(inp[0] / inp[1]);
                }

                else if (inp[1] == 0) {
                    outp = g_seed / g_cmdcount;
                }

                else {
                    outp = g_seed / g_cmdcount;
                }
            }

            else {
                outp = g_seed / g_cmdcount;
            }

            return outp;
        }

        double o_arccos(const std::vector<double>& inp) {

            double outp;

            if (inp.size() == 1) {

                if (-1.0 <= inp[0] && inp[0] <= 1.0) {
                    outp = std::acos(inp[0]);
                }

                else if (inp[0] < -1.0) {
                    outp = g_seed * g_cmdcount * g_startuptime * inp[0];
                }

                else {
                    outp = g_seed * g_cmdcount * g_startuptime / inp[0];
                }
            }

            else if (inp.size() == 2) {

                if (inp[1] != 0 && std::abs(inp[0]) <= std::abs(inp[1])) {
                    outp = std::acos(inp[0] / inp[1]);
                }

                else if (inp[1] == 0) {
                    outp = g_cmdcount * std::pow(g_pi, 42) / g_seed;
                }

                else {
                    outp = g_cmdcount * std::pow(g_pi, 42) / g_seed;
                }
            }

            else {
                outp = g_cmdcount * std::pow(g_pi, 42) / g_seed;
            }

            return outp;
        }

        double o_arctan(const std::vector<double>& inp) {

            double outp;

            if (inp.size() == 1) {
                outp = std::atan(inp[0]);
            }

            else if (inp.size() == 2) {

                if (inp[1] != 0) {
                    outp = std::atan(inp[0] / inp[1]);
                }

                else if (inp[1] == 0) {
                    outp = g_cmdcount * std::pow(g_pi, 42) / g_seed;
                }

                else {
                    outp = g_cmdcount * std::pow(g_pi, 42) / g_seed;
                }
            }

            else {
                outp = g_cmdcount * std::pow(g_pi, 42) / g_seed;
            }

            return outp;
        }

        double o_arcsec(const std::vector<double>& inp) {

            double outp;
            
            if (inp.size() == 1) {

                if (std::abs(inp[0]) >= 1.0) {
                    outp = std::acos(1 / inp[0]);
                }
                
                else {
                    outp = g_seed * g_cmdcount * g_startuptime / inp[0];
                }
            }

            else if (inp.size() == 2) {

                if (inp[1] != 0 && inp[0] != 0 && std::abs(inp[1]) <= std::abs(inp[0]))    {
                    outp = std::acos(inp[1] / inp[0]);
                }

                else if (inp[1] == 0) {
                    outp = g_seed / g_cmdcount;
                }

                else {
                    outp = g_seed / g_cmdcount;
                }
            }

            else {
                outp = g_seed / g_cmdcount;
            }

            return outp;
        
        }

        double o_arccsc(const std::vector<double>& inp) {

            double outp;
            
            if (inp.size() == 1) {

                if (std::abs(inp[0]) >= 1.0) {
                    outp = std::asin(1 / inp[0]);
                }

                else {
                    outp = g_seed * g_cmdcount * g_startuptime * inp[0];
                }
            }

            else if (inp.size() == 2) {

                if (inp[1] != 0 && inp[0] != 0 && std::abs(inp[1]) <= std::abs(inp[0]))    {
                    outp = std::asin(inp[1] / inp[0]);
                }

                else if (inp[1] == 0) {
                    outp = g_seed / g_cmdcount;
                }

                else {
                    outp = g_seed / g_cmdcount;
                }
            }

            else {
                outp = g_seed / g_cmdcount;
            }

            return outp;

        }

        double o_arccot(const std::vector<double>& inp) {

            double outp;

            if (inp.size() == 1) {
                outp = g_pi / 2 - std::atan(inp[0]);
            }

            else if (inp.size() == 2) {

                if (inp[1] != 0) {
                    outp = g_pi / 2 - std::atan(inp[0] / inp[1]);
                }

                else if (inp[1] == 0) {
                    outp = g_cmdcount * std::pow(g_pi, 42) / g_seed;
                }

                else {
                    outp = g_cmdcount * std::pow(g_pi, 42) / g_seed;
                }
            }

            else {
                outp = g_cmdcount * std::pow(g_pi, 42) / g_seed;
            }

            return outp;

        }
    }

}

namespace mf = maethfunc;

void maeth_parse(const std::vector<std::string> maeth_inp) {

    if (maeth_inp.size() <= 2) {
        std::cout << "\nThe fuck did you expect?\n\n";
        return;
    }
    
    int save_register = -1; //default

    std::vector<double> numbers = maethfunc::inp2d(maeth_inp);
    std::string operation = maeth_inp[0];

    bool _try = true;

    try {
        int save_register = std::stoi(maeth_inp[1]);
    }

    catch (const std::invalid_argument& e) {

        nf::log::ewlog("WARNING", g_currentinput, g_currentcmd, g_currentargs, {"INVALID REGISTER NUMBER. [" + maeth_inp[1] + "] is not a valid register.", "ERROR: Invalid Argument: [" + maeth_inp[1] + "]", "REGISTER SET TO DEFAULT [-1], RESULT WILL NOT BE SAVED"});
        std::cout << "\n[\nWARNING: provided save register [" << maeth_inp[1] << "] is not valid, [save_register] set to default [-1], result will not be saved.\n]\n";
        _try = false;
    
    }

    catch (const std::out_of_range& e) {

        nf::log::ewlog("WARNING", g_currentinput, g_currentcmd, g_currentargs, {"\t INVALID REGISTER NUMBER. [" + maeth_inp[1] + "] is not a valid register.", "ERROR: Out of Range: [" + maeth_inp[1] + "]", "REGISTER SET TO DEFAULT [-1], RESULT WILL NOT BE SAVED"});
        std::cout << "\n[\nWARNING: provided save register [" << maeth_inp[1] << "] is not valid, [save_register] set to default [-1], result will not be saved.\n]\n";
        _try = false;

    }

    if (_try) {
        save_register = std::stoi(maeth_inp[1]);
    }

    double result;

    if (operation == "+" || operation == "add" || operation == "addition") {
        if (numbers.size() != 1) {
            result = mf::alg::add(numbers);
        }
    }

    else if (operation == "*" || operation == "mult" || operation == "multiplication" || operation == "multiply") {
        if (numbers.size() != 1) {
            result = mf::alg::multiply(numbers);
        }
    }

    else if (operation == "-" || operation == "sub" || operation == "subtraction" || operation == "subtract") {
        if (numbers.size() != 1) {
            result = mf::alg::subtract(numbers);
        }
    }

    else if (operation == "/" || operation == "div" || operation == "division" || operation == "divide") {
        if (numbers.size() != 1) {
            result = mf::alg::divide(numbers);
        }
    }

    else if (operation == "lr**" || operation == "lr^" || operation == "lre" || operation == "lrexponentiation") {
        if (numbers.size() != 1) {
            result = mf::alg::lr_exponent(numbers);
        }
    }

    else if (operation == "**" || operation == "^" || operation == "exp" || operation == "exponentiation") {
        if (numbers.size() != 1) {
            result = mf::alg::trad_rl_exponent(numbers);
        }
    }

    else if (operation == "sin" || operation == "sine" || operation == "forgivemeforihavesined" || operation == "forgivemysine") {
        result = mf::trig::o_sin(mf::mode2rad(numbers));
    }

    else if (operation == "cos" || operation == "cosine" || operation == "coswhynot" || operation == "cosyeah") {
        result = mf::trig::o_cos(mf::mode2rad(numbers));
    }

    else if (operation == "tan" || operation == "tangent" || operation == "taned") {
        result = mf::trig::o_tan(mf::mode2rad(numbers));
    }

    else if (operation == "cot" || operation == "cotangent") {
        result = mf::trig::o_cot(mf::mode2rad(numbers));
    }

    else if (operation == "sec" || operation == "secant") {
        result = mf::trig::o_sec(mf::mode2rad(numbers));
    }

    else if (operation == "csc" || operation == "cosecant") {
        result = mf::trig::o_csc(mf::mode2rad(numbers));
    }

    else if (operation == "pth" || operation == "pyth" || operation == "pythagorean" || operation == "a2b2c2" || operation == "babylonian" || operation == "righttheorem") {
        result = mf::trig::o_pth(numbers);
    }

    else if (operation == "arcsin" || operation == "-sin" || operation == "sin-1" || operation == "arcsine" || operation == "ididnotsine" || operation == "forgivensine" || operation == "asin") {
        result = mf::rad2mode(mf::trig::o_arcsin(numbers));
    }

    else if (operation == "arccos" || operation == "-cos" || operation == "cos-1" || operation == "arccosine" || operation == "acos") {
        result = mf::rad2mode(mf::trig::o_arccos(numbers));
    }

    else if (operation == "arctan" || operation == "-tan" || operation == "tan-1" || operation == "arctangent" || operation == "atan") {
        result = mf::rad2mode(mf::trig::o_arctan(numbers));
    }

    else if (operation == "arcsec" || operation == "-sec" || operation == "sec-1" || operation == "arcsecant" || operation == "asec") {
        result = mf::rad2mode(mf::trig::o_arcsec(numbers));
    }

    else if (operation == "arccsc" || operation == "-csc" || operation == "csc-1" || operation == "arccosecant" || operation == "acsc") {
        result = mf::rad2mode(mf::trig::o_arccsc(numbers));
    }  

    else if (operation == "arccot" || operation == "-cot" || operation == "cot-1" || operation== "arccotangent" || operation == "acot") {
        result = mf::rad2mode(mf::trig::o_arccot(numbers));
    }

    if (save_register >= 0 && 255 >= save_register) {
        maeth_storreg[save_register] = result;
    }

    else {
        nf::log::ewlog("WARNING", g_currentinput, g_currentcmd, g_currentargs, {"WARNING:\tprovided save register [" + std::to_string(save_register) + "] is outside of bounds, result will not be stored."});
        std::cout << "\n[\nWARNING: provided save register [" << save_register << "] is outside of bounds, result will not be saved.\n]\n";
    }

    std::cout << "\n\t" << result << "\n\n";

}

void clear(const std::string& clear_option) {

    if (clear_option == "mild" || clear_option == "MILD" || clear_option == "reallyfuckingmildandcalm") {
        std::cout << "\033[2J\033[1;1H";
    }

    else {
        std::cout << "\033[3J\033c";
    }

}

void why(const std::string& why_input) {

    std::vector<std::string> answers = {"Yes.", "I said yes.", "You're still there?", "Fine, yesn't.", "OH, IT IS YOU AGAIN??", "I swear...", "...", "Fuck you", "Because I wanted to, I did not want to need to write a while paragraph abotu why I wanted to, so you can be happy with what you get from this sentence that for some reason still fits within the source code, I love writing long strings in lists to be honest. HELP, I'M STUCK HERE, AAAAAAAAHHHHH-", "HELP", "Oh...", "..."};
    std::vector<std::string> alt_answers = {"Well, it is quite interesting... I don't know why \"this\".", "Please stop asking.", "Hell no.", "Yeah, I will not answer that.", "..."};
    
    std::cout << "\n";

    if (why_input == "") {

        if (0 <= g_whycount && g_whycount < answers.size() && g_whycountup) {
            std::cout << answers[g_whycount];
            g_whycount++;
        }

        else if (g_whycountup) {
            std::cout << "ERROR";
            g_whycount++;
        } 

        else {
            std::cout << "This is a meaningless link: https://www.youtube.com/watch?v=dQw4w9WgXcQ";
        }

    }

    std::cout << "\n\n";

}

void echos() {

    std::cout << "\nEcho\n";
    std::this_thread::sleep_for(std::chrono::seconds(1));
    std::cout << "\nEcho...\n";
    std::this_thread::sleep_for(std::chrono::seconds(1));
    std::cout << "\nEch....\n";
    std::this_thread::sleep_for(std::chrono::seconds(1));
    std::cout << "\nEch......\n";
    std::this_thread::sleep_for(std::chrono::seconds(1));
    std::cout << "\nEc.......\n";
    std::this_thread::sleep_for(std::chrono::seconds(1));
    std::cout << "\nE..........\n\n";
    std::this_thread::sleep_for(std::chrono::seconds(1));
    
    for (std::size_t x = 0; x < 32; x++) {
        std::cout << ".";
        std::this_thread::sleep_for(std::chrono::milliseconds(250));
    }
    
    std::this_thread::sleep_for(std::chrono::seconds(2));
    std::cout << "\n\nBOO\n\n";

}

void help() {

    std::cout << "\n";
    std::cout << "why - tells you why\n\n";
    std::cout << "cls - this does stuff, try it.\n\n";
    std::cout << "clear - clears the terminal, optionally use 'sbb' or 'nuke' appended to it\n\n";
    std::cout << "echo - echo string\n\n        Modes: -c, -f\n\n        Correct syntax: echo (-c c/-f) <filename | only for -f> \"message\"\n\n";

}

void echo(const std::string& mode, const std::string& msg) {
    
    if (mode != "-c" && mode != "-f") {
        std::cout << "\nInvalid mode(s)\n\n";
        return;
    }

    if (mode == "-c") {
        std::cout << "\n" + msg + "\n\n";
    }

    else if (mode == "-f") {

        std::ofstream file (g_path / g_activefile, std::ios::app);
        file << msg << "\n";
        file.close();
        std::cout << "\nWritten to: " << g_path << g_activefile << "\n\n";

    }

}

void cvar(const std::string& choice) {

    if (choice == "*" || choice == "all") {

        std::cout << "\nActive Path:        ";
        std::cout << g_path;
        std::cout << "\nActive File:        ";
        std::cout << g_activefile;
        std::cout << "\nCommand Count:      ";
        std::cout << g_cmdcount;

    }

    else if (choice == "whycount") {
        std::cout << "\nWhy Count:          ";
        std::cout << g_whycount;
    }

    else if (choice == "cmdcount" || choice == "commandcount") {
        std::cout << "\nCommand Count:      ";
        std::cout << g_cmdcount;
    }

    else if (choice == "path" || choice == "activepath") {
        std::cout << "\nActive Path:        ";
        std::cout << g_path;
    }

    else if (choice == "file" || choice == "activefile") {
        std::cout << "\nActive File:        ";
        std::cout << g_activefile;
    }

    else if (choice == "ciscount") {
        std::cout << "\nCis Count:          ";
        std::cout << g_ciscount;
    }

    else if (choice == "countupwhy" || choice == "whycountup" || choice == "countupwhycount" || choice == "countwhy") {
        std::cout << "\nCount Why";
        std::cout << g_whycountup;
    }

    std::cout << "\n\n";

}

void setvar(const std::string& choice, const std::string& contents) { //not implemented yet

    if (choice == "whycount") {
        
    }

    else if (choice == "cmdcount" || choice == "commandcount") {
        
    }

    else if (choice == "path" || choice == "activepath") {
        
    }

    else if (choice == "file" || choice == "activefile") {
        
    }

    else if (choice == "ciscount") {

    }

    else if (choice == "countupwhy" || choice == "whycountup" || choice == "countupwhycount" || choice == "countwhy") {
        
    }

}

void printexactlynineteenasciifullblocks() {

    for (int x = 0; x < 19; x ++) {
         std::cout << "\xDB";
    }

}

void tflag() {

    std::cout << "\n";

    std::cout << "\t\n\x1b[38;2;91;206;250m";
    printexactlynineteenasciifullblocks();

    std::cout << "\t\n\x1b[38;2;245;169;184m";
    printexactlynineteenasciifullblocks();

    std::cout << "\t\n\x1b[38;2;255;255;255m";
    printexactlynineteenasciifullblocks();
    
    std::cout << "\t\n\x1b[38;2;245;169;184m";
    printexactlynineteenasciifullblocks();
    
    std::cout << "\t\n\x1b[38;2;91;206;250m";
    printexactlynineteenasciifullblocks();
    
    std::cout << "\t\x1b[0m";

    std::cout << "\n\n\n";

}

void check_cmd(const std::string& input) {


    std::string cmd;
    std::vector<std::string> arguments = split(input);

    if (arguments.empty()) {
        return;
    }

    cmd = arguments[0];
    g_currentcmd = cmd;
    arguments.erase(arguments.cbegin());
    g_currentargs = arguments;

    if (cmd == "cls") {

        g_run = false;
        clear("");
        return;

    }

    if (cmd == "help") {
        help();
    }

    else if (cmd == "why") {

        if (arguments.size() > 1) {
            why(arguments[1]);
        }
        
        else {
            why("");
        }

    }

    else if (cmd == "whz") {
        std::cout << "\nDid you switch keyboard layouts again?\n\n";
    }

    else if (cmd == "cis") {

        if (g_ciscount == 0) {
            std::cout << "\nDid you mean cls? I mean, I don't blame you for saying that to me, that could mean you're nb, trans or just straight up cis.\n\n";
            g_ciscount++;
        }
        
        else if(g_ciscount == 1) {
            std::cout << "\nNah, not again, just do cls.\n\n";
            g_ciscount++;
        }

        else if (g_ciscount == 2) {
            std::cout << "\nFine. I get it.\n\n";
            g_ciscount++;
        }

        else {
            std::cout << "\nI GET IT.\n\n";
        }

    }

    else if (cmd == "echos") {
        echos();
    }

    else if (cmd == "clear") {

        if (arguments.size() == 1) {
            clear(arguments[0]);
        }
        else {
            clear(""); //Might add options later
        }
    }

    else if (cmd == "echo") {

        if (arguments.size() > 1) {
            echo(arguments[0], arguments[1]);
        }

        else if (arguments.size() == 1) {
            echo(arguments[0], "You sure? Try again next time.");
        }

        else {
            std::cout << "\nGenuinely, what's wrong with you?\n\n";
        }
        
    }

    else if (cmd == "cvar" || cmd == "checkvar" || cmd == "checkvariable") {
        
        if (arguments.size() > 0) {
            cvar(arguments[0]);
        }

        else {
            std::cout << "\nHow did you even think this would work?\n\n";
        }

    }

    else if (cmd == "kms") {
        std::cout << "\nDon't. Just don't. If you really are considering it, there is help to get.\n\n";
    }

    else if (cmd == "notcis") {
        std::cout << "\n" << g_cmdcount << "\n\nOk.\n\n";
    }

    else if (cmd == "trigmode" || cmd == "anglemode") {

        mf::trigmode(arguments[0]);

        if (g_trigmode != "wrong") {
            std::cout << "\n Switched global angle mode to [" << g_trigmode << "]\n\n";
        }

        else {
            std::cout << "\n Switched global angle mode to [something]\n\n";
        }

    }

    else if (cmd == "m" || cmd == "meth" || cmd == "math" || cmd == "maeth" || cmd == "mathematics") {
        
        if (arguments.size() == 0) {
            return;
        }
        
        else {

            g_currentcmd = cmd + " " + arguments[0];
            g_currentargs.erase(g_currentargs.cbegin());
            maeth_parse(arguments);

        }

    }

    else if (cmd == "log" || cmd == "logging") {
        
        if (arguments.size() == 2) {
            nf::log::logging(arguments[0], arguments[1]);
        }

        else if (arguments.size() == 1) {
            nf::log::logging(arguments[0], "");
        }

        else {
            std::cout << "\n[" << arguments.size() << "] is not a recognised amount of arguments for this command.\n\n";
        }

    }

    else if (cmd == "thiswillbesomewhathardtogettobutimtrans" || cmd == "iamtransandspecificallythirtysevendashes" || cmd == "trans------------------------------------" || cmd == "trans.0.1.0-alpha") {
        tflag();
    }

    else {
        std::cout << "\n[" << cmd << "]\tis not a recognised command or operation.\n\n";
    }

    return;
}

int main(void) {

    nf::on_startup();
    
    std::string input;
    
    while (g_run) {
        
        std::cout << ">>> ";
        std::getline(std::cin, input); //If I do not use getline it will only take the first complete string out of the input, thank you Kira for making me realise that... By giving me code without getline.
        g_currentinput = input;
        g_cmdcount++;

        check_cmd(input);

    }
}


/*
Light Blue: 5BCEFA (RGB: 91, 206, 250)
Light Pink: F5A9B8 (RGB: 245, 169, 184)
Dark White: FFFFFF (RGB: 255, 255, 255) ⁠
Light Pink: F5A9B8 (RGB: 245, 169, 184)
Light Blue: 5BCEFA (RGB: 91, 206, 250)
\x1b[38;2;r;g;bm
*/