#include <iostream>

extern "C" void Debug(bool Enable)
{
	std::cout << "Debug " << Enable << std::endl;
}

extern "C" void Set_HTML_Path(std::string Path)
{
    std::cout << "Set_HTML_Path(" << Path << ")" << std::endl;
}

extern "C" void Set_Paths(std::string Resources)
{
	std::cout << "Set_Paths(" << Resources << ")" << std::endl;
}

extern "C" void Configure(std::string Type, std::string Host, int Port)
{
	std::cout << "Configure " << Type << " " << Host << " " << Port << std::endl;
}

extern "C" void Server()
{
	std::cout << "Server" << std::endl;
}

extern "C" void Stop_Server()
{
	std::cout << "Stop_Server" << std::endl;
}

extern "C" void Connect(std::string Type)
{
	std::cout << "Connect " << Type << std::endl;
}

extern "C" void Disconnect(std::string Type)
{
	std::cout << "Disconnect " << Type << std::endl;
}

extern "C" void Send(std::string Type, std::string Message)
{
	std::cout << "Send " << Type << ", " << Message << std::endl;
}

extern "C" void Receive(std::string Type)
{
	std::cout << "Receive " << Type << std::endl;
}

extern "C" void Get_IP(std::string Domain)
{
	std::cout << "Get_IP " << Domain << std::endl;
}

extern "C" void Run(std::string Script)
{
	std::cout << "Run " << Script << std::endl;
}

extern "C" void Download(std::string Remote, std::string Local)
{
	std::cout << "Download " << Remote << ", " << Local  << std::endl;
}

extern "C" bool Configure_TLS(std::string Certificate,std::string Key){std::cout<<"Configure_TLS "<<Certificate<<" "<<Key<<std::endl;return true;}
extern "C" void Disable(std::string Type){std::cout<<"Disable "<<Type<<std::endl;}
extern "C" std::string Last_Error(){std::cout<<"Last_Error"<<std::endl;return "";}
extern "C" bool Is_Server_Running(){std::cout<<"Is_Server_Running"<<std::endl;return false;}

// Optional utility API stubs preserve the legacy smoke-test output.
extern "C" int Utilities_Version(){return 1;}
extern "C" bool Share_Start(std::string a0,int a1,std::string a2){return false;}
extern "C" void Share_Stop(){}
extern "C" std::string Share_Value(std::string a0){return "";}
extern "C" bool Remote_List(std::string a0,int a1,std::string a2,std::string a3){return false;}
extern "C" bool Remote_Download(std::string a0,int a1,std::string a2,std::string a3,std::string a4){return false;}
extern "C" void Remote_Cancel(){}
extern "C" std::string Remote_Value(std::string a0){return "";}
extern "C" std::string Remote_Items(){return "";}
extern "C" std::string Remote_Entry(int a0,std::string a1){return "";}
extern "C" std::string Remote_Directory(){return "";}
extern "C" std::string Remote_Parent(){return "";}
extern "C" bool Chat_Host(int a0,std::string a1){return false;}
extern "C" bool Chat_Join(std::string a0,int a1,std::string a2){return false;}
extern "C" bool Chat_Send(std::string a0){return false;}
extern "C" void Chat_Close(){}
extern "C" std::string Chat_Value(std::string a0){return "";}
extern "C" std::string Chat_Log(){return "";}
