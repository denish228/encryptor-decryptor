#include<iostream>
#include<filesystem>
#include "src/app/processes/ProcessManagement.hpp"
#include"src/app/processes/Task.hpp"

namespace fs=std::filesystem;
using namespace std;

int main()
{
    string directory;
    string action;

    cout<<"Enter directory path : "<<endl;
    getline(cin,directory);

    cout<<"Enter action (ENCRYPT/DECRYPT) : "<<endl;
    getline(cin,action);

    try
    {
        if(fs::exists(directory) && fs::is_directory(directory))
        {
            ProcessManagement processManagement;

            for(const auto &entry:fs::recursive_directory_iterator(directory))
            {
                if(entry.is_regular_file())
                {
                    string filepath=entry.path().string();
                    IO io(filepath);

                    fstream f_stream=move(io.getFileStream());

                    if(f_stream.is_open())
                    {
                        Action taskAction={action=="ENCRYPT"?Action::ENCRYPT:Action::DECRYPT};
                        auto task=make_unique<Task>(move(f_stream),taskAction,filepath);
                        processManagement.submitToQueue(move(task));
                    }
                    else
                    {
                        cout<<"unable to open the file : "<<filepath<<endl;
                    }
                }
            }
            processManagement.executeTasks();
        }
        else
        {
            cout<<"Invalid directory path : "<<endl;
        }
    }
    catch(const fs::filesystem_error& ex)
    {
        std::cout <<"file system error: "<< ex.what() << '\n';
    }
    
}
