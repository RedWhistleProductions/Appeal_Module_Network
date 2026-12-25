#include "Plugin.h"
#include "Data_Source.h"

Plugin Module;
bool Module_Debug = false;

// Function Pointers for Key Words
void (*Debug)(bool Enable);
void (*Set_Paths)(std::string Resources);
void (*Set_HTML_Path)(std::string Path);
void (*Configure)(std::string Type, std::string Host, int Port);
bool (*Configure_TLS)(std::string,std::string)=nullptr;
void (*Disable)(std::string)=nullptr;
std::string (*Last_Error)()=nullptr;
bool (*Is_Server_Running)()=nullptr;
void (*Server)();
void (*Stop_Server)();
void (*Connect)(std::string Type);
void (*Disconnect)(std::string Type);
void (*Send)(std::string Type, std::string Message);
void (*Receive)(std::string Type);
void (*Get_IP)(std::string Domain);
void (*Run)(std::string Script);
void (*Download)(std::string Remote, std::string Local);
int (*Utilities_Version)()=nullptr;
bool (*Share_Start)(std::string,int,std::string)=nullptr;
void (*Share_Stop)()=nullptr;
std::string (*Share_Value)(std::string)=nullptr;
bool (*Remote_List)(std::string,int,std::string,std::string)=nullptr;
bool (*Remote_Download)(std::string,int,std::string,std::string,std::string)=nullptr;
void (*Remote_Cancel)()=nullptr;
std::string (*Remote_Value)(std::string)=nullptr;
std::string (*Remote_Items)()=nullptr;
std::string (*Remote_Entry)(int,std::string)=nullptr;
std::string (*Remote_Directory)()=nullptr;
std::string (*Remote_Parent)()=nullptr;
bool (*Chat_Host)(int,std::string)=nullptr;
bool (*Chat_Join)(std::string,int,std::string)=nullptr;
bool (*Chat_Send)(std::string)=nullptr;
void (*Chat_Close)()=nullptr;
std::string (*Chat_Value)(std::string)=nullptr;
std::string (*Chat_Log)()=nullptr;
int (*Game_Version)()=nullptr;
bool (*Game_Host)(int,std::string)=nullptr;
bool (*Game_Join)(std::string,int,std::string)=nullptr;
bool (*Game_Poll)()=nullptr;
bool (*Game_Wait)(int)=nullptr;
std::string (*Game_Value)(std::string)=nullptr;
bool (*Game_Send_Input)(std::string)=nullptr;
bool (*Game_Send_Update)(int,std::string)=nullptr;
int (*Game_Broadcast)(std::string)=nullptr;
bool (*Game_Kick)(int)=nullptr;
void (*Game_Close)()=nullptr;
bool (*Game_Publish_Script)(std::string,std::string)=nullptr;
bool (*Game_Request_Script)(std::string)=nullptr;
bool (*Game_Save_Script)(std::string)=nullptr;
// End of Function Pointers for Key Words

template<typename T>
void Assign(std::string Name, T &Function)
{
    Module.Assign(Name, Function);
}

extern "C" void Init(std::string Name)
{
    Module.Load(Name);
    Assign("Debug", Debug);
    Assign("Set_Paths", Set_Paths);
    Assign("Set_HTML_Path", Set_HTML_Path);
    Assign("Configure", Configure);
    Assign("Configure_TLS",Configure_TLS);
    Assign("Disable",Disable);
    Assign("Last_Error",Last_Error);
    Assign("Is_Server_Running",Is_Server_Running);
    Assign("Server", Server);
    Assign("Stop_Server", Stop_Server);
    Assign("Connect", Connect);
    Assign("Disconnect", Disconnect);
    Assign("Send", Send);
    Assign("Receive", Receive);
    Assign("Get_IP", Get_IP);
    Assign("Run", Run);
    Assign("Download", Download);
    Assign("Utilities_Version", Utilities_Version);
    Assign("Share_Start", Share_Start);
    Assign("Share_Stop", Share_Stop);
    Assign("Share_Value", Share_Value);
    Assign("Remote_List", Remote_List);
    Assign("Remote_Download", Remote_Download);
    Assign("Remote_Cancel", Remote_Cancel);
    Assign("Remote_Value", Remote_Value);
    Assign("Remote_Items", Remote_Items);
    Assign("Remote_Entry", Remote_Entry);
    Assign("Remote_Directory", Remote_Directory);
    Assign("Remote_Parent", Remote_Parent);
    Assign("Chat_Host", Chat_Host);
    Assign("Chat_Join", Chat_Join);
    Assign("Chat_Send", Chat_Send);
    Assign("Chat_Close", Chat_Close);
    Assign("Chat_Value", Chat_Value);
    Assign("Chat_Log", Chat_Log);
    Assign("Game_Version",Game_Version);
    Assign("Game_Host",Game_Host);
    Assign("Game_Join",Game_Join);
    Assign("Game_Poll",Game_Poll);
    Assign("Game_Wait",Game_Wait);
    Assign("Game_Value",Game_Value);
    Assign("Game_Send_Input",Game_Send_Input);
    Assign("Game_Send_Update",Game_Send_Update);
    Assign("Game_Broadcast",Game_Broadcast);
    Assign("Game_Kick",Game_Kick);
    Assign("Game_Close",Game_Close);
    Assign("Game_Publish_Script",Game_Publish_Script);
    Assign("Game_Request_Script",Game_Request_Script);
    Assign("Game_Save_Script",Game_Save_Script);

}

extern "C" void Interpreter(Data_Source *Data)
{
    std::string Command;
    *Data >> Command;

    if(Command == "Init")
    {
        std::string Name;
        *Data >> Name;
        Init(Name);
    }
    else if(Command == "Debug")
    {
        std::string Value;
        *Data >> Value;
        if(Value == "1" || Value == "On" || Value == "on" || Value == "True" || Value == "true")
        {
            Module_Debug = true;
        }
        else if(Value == "0" || Value == "Off" || Value == "off" || Value == "False" || Value == "false")
        {
            Module_Debug = false;
        }
        if(Debug != nullptr) Debug(Module_Debug);
    }
    else if(Command == "Set_Paths")
    {
        std::string Resources;
        *Data >> Resources;
        if(Set_Paths != nullptr) Set_Paths(Resources);
    }
    else if(Command == "Set_HTML_Path")
    {
        std::string Path;
        *Data >> Path;
        if(Set_HTML_Path != nullptr) Set_HTML_Path(Path);
    }
    else if(Command == "Configure")
    {
        std::string Type, Host;
        int Port;
        *Data >> Type;
        *Data >> Host;
        *Data >> Port;
        if(Configure != nullptr) Configure(Type, Host, Port);
    }
    else if(Command=="Configure_TLS"){
        std::string certificate,key;*Data>>certificate;*Data>>key;
        if(!Configure_TLS)throw std::runtime_error("Network plugin does not support HTTPS");
        Data->Return_Value(Configure_TLS(certificate,key)?"1":"0");
    }
    else if(Command=="Disable"){
        std::string type;*Data>>type;if(!Disable)throw std::runtime_error("Network plugin does not support disabling endpoints");Disable(type);
    }
    else if(Command=="Last_Error")Data->Return_Value(Last_Error?Last_Error():"Network plugin does not support diagnostics");
    else if(Command=="Is_Server_Running")Data->Return_Value(Is_Server_Running && Is_Server_Running()?"1":"0");
    else if(Command == "Server")
    {
        if(Server != nullptr) Server();
    }
    else if(Command == "Stop_Server")
    {
        if(Stop_Server != nullptr) Stop_Server();
    }
    else if(Command == "Connect")
    {
        std::string Type;
        *Data >> Type;
        if(Connect != nullptr) Connect(Type);
    }
    else if(Command == "Disconnect")
    {
        std::string Type;
        *Data >> Type;
        if(Disconnect != nullptr) Disconnect(Type);
    }
    else if(Command == "Send")
    {
        std::string Type, Message;
        *Data >> Type;
        *Data >> Message;
        if(Send != nullptr) Send(Type, Message);
    }
    else if(Command == "Receive")
    {
        std::string Type;
        *Data >> Type;
        if(Receive != nullptr) Receive(Type);
    }
    else if(Command == "Get_IP")
    {
        std::string Domain;
        *Data >> Domain;
        if(Get_IP != nullptr) Get_IP(Domain);
    }
    else if(Command == "Run")
    {
        std::string Script;
        *Data >> Script;
        if(Run != nullptr) Run(Script);
    }
    else if(Command == "Download")
    {
        std::string Remote, Local;
        *Data >> Remote;
        *Data >> Local;
        if(Download != nullptr) Download(Remote, Local);
    }
    else if(Command=="Utilities_Version") {
        if(!Utilities_Version)throw std::runtime_error("Update the Network plugin: utility APIs are required");
        Data->Return_Value(std::to_string(Utilities_Version()));
    }
    else if(Command=="Share_Start") {
        std::string a0; *Data >> a0;
        int a1; *Data >> a1;
        std::string a2; *Data >> a2;
        if(!Share_Start)throw std::runtime_error("Update the Network plugin: utility APIs are required");
        Data->Return_Value(Share_Start(a0,a1,a2)?"1":"0");
    }
    else if(Command=="Share_Stop") {
        if(!Share_Stop)throw std::runtime_error("Update the Network plugin: utility APIs are required");
        Share_Stop();
    }
    else if(Command=="Share_Value") {
        std::string a0; *Data >> a0;
        if(!Share_Value)throw std::runtime_error("Update the Network plugin: utility APIs are required");
        Data->Return_Value(Share_Value(a0));
    }
    else if(Command=="Remote_List") {
        std::string a0; *Data >> a0;
        int a1; *Data >> a1;
        std::string a2; *Data >> a2;
        std::string a3; *Data >> a3;
        if(!Remote_List)throw std::runtime_error("Update the Network plugin: utility APIs are required");
        Data->Return_Value(Remote_List(a0,a1,a2,a3)?"1":"0");
    }
    else if(Command=="Remote_Download") {
        std::string a0; *Data >> a0;
        int a1; *Data >> a1;
        std::string a2; *Data >> a2;
        std::string a3; *Data >> a3;
        std::string a4; *Data >> a4;
        if(!Remote_Download)throw std::runtime_error("Update the Network plugin: utility APIs are required");
        Data->Return_Value(Remote_Download(a0,a1,a2,a3,a4)?"1":"0");
    }
    else if(Command=="Remote_Cancel") {
        if(!Remote_Cancel)throw std::runtime_error("Update the Network plugin: utility APIs are required");
        Remote_Cancel();
    }
    else if(Command=="Remote_Value") {
        std::string a0; *Data >> a0;
        if(!Remote_Value)throw std::runtime_error("Update the Network plugin: utility APIs are required");
        Data->Return_Value(Remote_Value(a0));
    }
    else if(Command=="Remote_Items") {
        if(!Remote_Items)throw std::runtime_error("Update the Network plugin: utility APIs are required");
        Data->Return_Value(Remote_Items());
    }
    else if(Command=="Remote_Entry") {
        int a0; *Data >> a0;
        std::string a1; *Data >> a1;
        if(!Remote_Entry)throw std::runtime_error("Update the Network plugin: utility APIs are required");
        Data->Return_Value(Remote_Entry(a0,a1));
    }
    else if(Command=="Remote_Directory") {
        if(!Remote_Directory)throw std::runtime_error("Update the Network plugin: utility APIs are required");
        Data->Return_Value(Remote_Directory());
    }
    else if(Command=="Remote_Parent") {
        if(!Remote_Parent)throw std::runtime_error("Update the Network plugin: utility APIs are required");
        Data->Return_Value(Remote_Parent());
    }
    else if(Command=="Chat_Host") {
        int a0; *Data >> a0;
        std::string a1; *Data >> a1;
        if(!Chat_Host)throw std::runtime_error("Update the Network plugin: utility APIs are required");
        Data->Return_Value(Chat_Host(a0,a1)?"1":"0");
    }
    else if(Command=="Chat_Join") {
        std::string a0; *Data >> a0;
        int a1; *Data >> a1;
        std::string a2; *Data >> a2;
        if(!Chat_Join)throw std::runtime_error("Update the Network plugin: utility APIs are required");
        Data->Return_Value(Chat_Join(a0,a1,a2)?"1":"0");
    }
    else if(Command=="Chat_Send") {
        std::string a0; *Data >> a0;
        if(!Chat_Send)throw std::runtime_error("Update the Network plugin: utility APIs are required");
        Data->Return_Value(Chat_Send(a0)?"1":"0");
    }
    else if(Command=="Chat_Close") {
        if(!Chat_Close)throw std::runtime_error("Update the Network plugin: utility APIs are required");
        Chat_Close();
    }
    else if(Command=="Chat_Value") {
        std::string a0; *Data >> a0;
        if(!Chat_Value)throw std::runtime_error("Update the Network plugin: utility APIs are required");
        Data->Return_Value(Chat_Value(a0));
    }
    else if(Command=="Chat_Log") {
        if(!Chat_Log)throw std::runtime_error("Update the Network plugin: utility APIs are required");
        Data->Return_Value(Chat_Log());
    }
    else if(Command=="Game_Version") {
        if(!Game_Version)throw std::runtime_error("Update Network plugin: multiplayer APIs required");
        Data->Return_Value(std::to_string(Game_Version()));
    }
    else if(Command=="Game_Host") {
        if(!Game_Host)throw std::runtime_error("Update Network plugin: multiplayer APIs required");
        int a0; *Data >> a0;
        std::string a1; *Data >> a1;
        Data->Return_Value(Game_Host(a0,a1)?"1":"0");
    }
    else if(Command=="Game_Join") {
        if(!Game_Join)throw std::runtime_error("Update Network plugin: multiplayer APIs required");
        std::string a0; *Data >> a0;
        int a1; *Data >> a1;
        std::string a2; *Data >> a2;
        Data->Return_Value(Game_Join(a0,a1,a2)?"1":"0");
    }
    else if(Command=="Game_Poll") {
        if(!Game_Poll)throw std::runtime_error("Update Network plugin: multiplayer APIs required");
        Data->Return_Value(Game_Poll()?"1":"0");
    }
    else if(Command=="Game_Wait") {
        if(!Game_Wait)throw std::runtime_error("Update Network plugin: multiplayer APIs required");
        int ms; *Data >> ms;
        Data->Return_Value(Game_Wait(ms)?"1":"0");
    }
    else if(Command=="Game_Value") {
        if(!Game_Value)throw std::runtime_error("Update Network plugin: multiplayer APIs required");
        std::string a0; *Data >> a0;
        Data->Return_Value(Game_Value(a0));
    }
    else if(Command=="Game_Send_Input") {
        if(!Game_Send_Input)throw std::runtime_error("Update Network plugin: multiplayer APIs required");
        std::string a0; *Data >> a0;
        Data->Return_Value(Game_Send_Input(a0)?"1":"0");
    }
    else if(Command=="Game_Send_Update") {
        if(!Game_Send_Update)throw std::runtime_error("Update Network plugin: multiplayer APIs required");
        int a0; *Data >> a0;
        std::string a1; *Data >> a1;
        Data->Return_Value(Game_Send_Update(a0,a1)?"1":"0");
    }
    else if(Command=="Game_Broadcast") {
        if(!Game_Broadcast)throw std::runtime_error("Update Network plugin: multiplayer APIs required");
        std::string a0; *Data >> a0;
        Data->Return_Value(std::to_string(Game_Broadcast(a0)));
    }
    else if(Command=="Game_Kick") {
        if(!Game_Kick)throw std::runtime_error("Update Network plugin: multiplayer APIs required");
        int a0; *Data >> a0;
        Data->Return_Value(Game_Kick(a0)?"1":"0");
    }
    else if(Command=="Game_Close") {
        if(!Game_Close)throw std::runtime_error("Update Network plugin: multiplayer APIs required");
        Game_Close();
    }
    else if(Command=="Game_Publish_Script") {
        if(!Game_Publish_Script)throw std::runtime_error("Update Network plugin: multiplayer APIs required");
        std::string a0; *Data >> a0;
        std::string a1; *Data >> a1;
        Data->Return_Value(Game_Publish_Script(a0,a1)?"1":"0");
    }
    else if(Command=="Game_Request_Script") {
        if(!Game_Request_Script)throw std::runtime_error("Update Network plugin: multiplayer APIs required");
        std::string a0; *Data >> a0;
        Data->Return_Value(Game_Request_Script(a0)?"1":"0");
    }
    else if(Command=="Game_Save_Script") {
        if(!Game_Save_Script)throw std::runtime_error("Update Network plugin: multiplayer APIs required");
        std::string a0; *Data >> a0;
        Data->Return_Value(Game_Save_Script(a0)?"1":"0");
    }
    else
    {
        if(Module_Debug) std::cout << "\tError: " << Command << " not found in Network Dictionary" << std::endl;
    }
}

extern "C" void Shutdown()
{
    Module.Unload();
}
