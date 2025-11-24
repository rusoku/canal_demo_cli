#include <windows.h>
#include <iostream>
#include <chrono>
#include <thread>
#include <atomic>
#include <csignal>
#include "canal.h"

struct devices{
    long handle;
    std::string serial;
};

struct devices  dev[12] = {
        {
            .serial = "\"0;00005469;125\""
        },
        {
            .serial = "\"0;00005440;125\""
        },
        {
            .serial = "\"0;00005514;125\""
        },
        {
            .serial = "\"0;00005473;125\""
        },
        {
            .serial = "\"0;00005454;125\""
        },
        {
            .serial = "\"0;00005485;125\""
        },
        {
            .serial = "\"0;00005502;125\""
        },
        {
            .serial = "\"0;00005520;125\""
        },
        {
            .serial = "\"0;00005508;125\""
        },
        {
            .serial = "\"0;00005507;125\""
        },
        {
            .serial = "\"0;00005480;125\""
        },
};

using namespace std::chrono_literals;
std::atomic_bool stop_thread_1(false);
std::atomic_bool keep_running(true);

void task1(std::string msg)
{
    struct structCanalMsg txcanmsg{.flags = CANAL_IDFLAG_EXTENDED,.id = 0};
    struct structCanalMsg rxcanmsg{0};

    while(stop_thread_1 == false) {
        CanalSend(dev[0].handle, &txcanmsg);
        std::this_thread::sleep_for(100ms);
        int res = CanalBlockingReceive(dev[3].handle, &rxcanmsg, 700);
        if (res == 0)
        {
            std::printf("Got rxcanmsg.id = %ld\n", rxcanmsg.id);
            std::fflush(stdout);
            if( rxcanmsg.id == txcanmsg.id )
            {
                std::printf("CAN messages equal\n");
                std::fflush(stdout);
            }else{
                std::printf("CAN messages NOTequal!\n");
                std::fflush(stdout);
            }
            if(txcanmsg.id <= 0x1FFFFFF){
                txcanmsg.id++;
            }
            else{
                txcanmsg.id = 0;
            }
        }
         else
        {
            std::printf("TIMEOUT!\n");
            std::fflush(stdout);
        }
    }
}

static void sig_handler(int _)
{
    (void)_;
    stop_thread_1 = true;
    keep_running = false;
    std::cout << "Sig_handler... \n";
}

int main(int argc, char *argv[]) {
    char ch;

    signal(SIGINT, sig_handler);
    std::cout.sync_with_stdio(false);
    setvbuf(stdout, (char*)nullptr, _IONBF, 0);
    std::cout << "Hello world \n";

    for(unsigned char a = 0; a < 11; a++){
        std::cout << "Opening... ";
        std::cout << dev[a].serial << std::endl;
        dev[a].handle = CanalOpen( dev[a].serial.c_str(), 0);
    }

    std::thread t1(task1, "Hello");

    while (keep_running){};
    t1.join();

    for(unsigned char a = 0; a < 11; a++){
        std::cout << "Closing... ";
        std::cout << dev[a].serial << std::endl;
        CanalClose(dev[a].handle);
    }

    std::this_thread::sleep_for(2000ms);
    std::system("pause");
return  0;
}
