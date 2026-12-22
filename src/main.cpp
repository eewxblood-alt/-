#include <windows.h>
#include <d3d11.h>
#include <tchar.h>
#include "imgui.h"
#include "backends/imgui_impl_win32.h"
#include "backends/imgui_impl_dx11.h"
#pragma comment(lib, "d3d11.lib")
static ID3D11Device* dev=nullptr; static ID3D11DeviceContext* ctx=nullptr;
static IDXGISwapChain* swapc=nullptr; static ID3D11RenderTargetView* rtv=nullptr;
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND,UINT,WPARAM,LPARAM);
static void target(){ID3D11Texture2D* b=nullptr;swapc->GetBuffer(0,IID_PPV_ARGS(&b));dev->CreateRenderTargetView(b,nullptr,&rtv);b->Release();}
static void releaseTarget(){if(rtv){rtv->Release();rtv=nullptr;}}
static HRESULT device(HWND w){
 DXGI_SWAP_CHAIN_DESC s{};s.BufferCount=2;s.BufferDesc.Format=DXGI_FORMAT_R8G8B8A8_UNORM;
 s.BufferDesc.RefreshRate={60,1};s.BufferUsage=DXGI_USAGE_RENDER_TARGET_OUTPUT;s.OutputWindow=w;
 s.SampleDesc.Count=1;s.Windowed=TRUE;s.SwapEffect=DXGI_SWAP_EFFECT_DISCARD;
 D3D_FEATURE_LEVEL l;const D3D_FEATURE_LEVEL ls[]={D3D_FEATURE_LEVEL_11_0,D3D_FEATURE_LEVEL_10_0};
 HRESULT h=D3D11CreateDeviceAndSwapChain(nullptr,D3D_DRIVER_TYPE_HARDWARE,nullptr,0,ls,2,D3D11_SDK_VERSION,&s,&swapc,&dev,&l,&ctx);
 if(SUCCEEDED(h))target();return h;
}
static void cleanup(){releaseTarget();if(swapc)swapc->Release();if(ctx)ctx->Release();if(dev)dev->Release();}
static LRESULT WINAPI wndproc(HWND h,UINT m,WPARAM w,LPARAM l){
 if(ImGui_ImplWin32_WndProcHandler(h,m,w,l))return 1;
 if(m==WM_SIZE&&dev&&w!=SIZE_MINIMIZED){releaseTarget();swapc->ResizeBuffers(0,LOWORD(l),HIWORD(l),DXGI_FORMAT_UNKNOWN,0);target();return 0;}
 if(m==WM_SYSCOMMAND&&(w&0xfff0)==SC_KEYMENU)return 0;
 if(m==WM_DESTROY){PostQuitMessage(0);return 0;}return DefWindowProc(h,m,w,l);
}
int WINAPI WinMain(HINSTANCE inst,HINSTANCE,LPSTR,int){
 WNDCLASSEX wc{sizeof(wc),CS_CLASSDC,wndproc,0,0,inst,nullptr,nullptr,nullptr,nullptr,_T("VOID_INTERNAL"),nullptr};
 RegisterClassEx(&wc);HWND win=CreateWindow(wc.lpszClassName,_T("VOID INTERNAL | Sandbox UI"),WS_OVERLAPPEDWINDOW,120,120,900,620,nullptr,nullptr,inst,nullptr);
 if(FAILED(device(win))){cleanup();UnregisterClass(wc.lpszClassName,inst);return 1;}
 ShowWindow(win,SW_SHOWDEFAULT);UpdateWindow(win);IMGUI_CHECKVERSION();ImGui::CreateContext();
 ImGuiIO& io=ImGui::GetIO();io.ConfigFlags|=ImGuiConfigFlags_NavEnableKeyboard;ImGui::StyleColorsDark();
 ImGuiStyle& st=ImGui::GetStyle();st.WindowRounding=10;st.FrameRounding=6;st.GrabRounding=6;
 st.Colors[ImGuiCol_WindowBg]=ImVec4(.055f,.06f,.08f,1);st.Colors[ImGuiCol_Header]=ImVec4(.31f,.29f,.75f,.75f);
 st.Colors[ImGuiCol_Button]=ImVec4(.25f,.24f,.55f,1);st.Colors[ImGuiCol_ButtonHovered]=ImVec4(.36f,.34f,.78f,1);
 ImGui_ImplWin32_Init(win);ImGui_ImplDX11_Init(dev,ctx);
 bool preview=true,frame=true,label=false,demo=false;float accent[3]={.48f,.45f,.95f};int tab=0;MSG msg{};
 while(msg.message!=WM_QUIT){
  if(PeekMessage(&msg,nullptr,0,0,PM_REMOVE)){TranslateMessage(&msg);DispatchMessage(&msg);continue;}
  ImGui_ImplDX11_NewFrame();ImGui_ImplWin32_NewFrame();ImGui::NewFrame();
  ImGui::SetNextWindowSize(ImVec2(760,500),ImGuiCond_FirstUseEver);
  ImGui::Begin("VOID  /  INTERNAL-STYLE SANDBOX",nullptr,ImGuiWindowFlags_NoCollapse);
  ImGui::TextColored(ImVec4(accent[0],accent[1],accent[2],1),"VOID");ImGui::SameLine();ImGui::TextDisabled("CS2 UI CONCEPT  |  OFFLINE SANDBOX");ImGui::Separator();
  ImGui::BeginChild("sidebar",ImVec2(150,0),true);const char* names[]={"Visuals","Training","Interface","Config"};
  for(int i=0;i<4;i++)if(ImGui::Selectable(names[i],tab==i,0,ImVec2(130,34)))tab=i;ImGui::EndChild();ImGui::SameLine();
  ImGui::BeginChild("content",ImVec2(0,0),false);
  if(tab==0){ImGui::Text("VISUAL PREVIEW");ImGui::TextDisabled("Controls affect only this local preview.");
   ImGui::Checkbox("Enable preview",&preview);ImGui::Checkbox("Bounding frame",&frame);ImGui::Checkbox("Player label",&label);
   ImGui::Separator();ImGui::Text("Preview");ImVec2 p=ImGui::GetCursorScreenPos();ImDrawList* d=ImGui::GetWindowDrawList();
   d->AddRectFilled(p,ImVec2(p.x+540,p.y+275),IM_COL32(22,24,34,255),8);d->AddText(ImVec2(p.x+18,p.y+15),IM_COL32(150,154,174,255),"LOCAL TEST SCENE");
   if(preview&&frame)d->AddRect(ImVec2(p.x+180,p.y+40),ImVec2(p.x+340,p.y+250),IM_COL32(124,116,255,255),4,0,2);
   if(preview&&label)d->AddText(ImVec2(p.x+180,p.y+18),IM_COL32(230,230,245,255),"TEST TARGET");ImGui::Dummy(ImVec2(540,280));
  }else if(tab==1){static float sens=1,fov=90;ImGui::Text("AIM TRAINING");ImGui::TextDisabled("Standalone practice settings; no game input.");
   ImGui::SliderFloat("Sensitivity",&sens,.1f,5,"%.2f");ImGui::SliderFloat("Practice FOV",&fov,60,120,"%.0f");
  }else if(tab==2){ImGui::Text("INTERFACE");ImGui::ColorEdit3("Accent color",accent);ImGui::Checkbox("Show ImGui demo window",&demo);}
  else{ImGui::Text("CONFIGURATION");if(ImGui::Button("Reset defaults")){preview=true;frame=true;label=false;accent[0]=.48f;accent[1]=.45f;accent[2]=.95f;}}
  ImGui::EndChild();ImGui::End();if(demo)ImGui::ShowDemoWindow(&demo);ImGui::Render();
  const float clear[4]={.035f,.038f,.052f,1};ctx->OMSetRenderTargets(1,&rtv,nullptr);ctx->ClearRenderTargetView(rtv,clear);
  ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());swapc->Present(1,0);
 }
 ImGui_ImplDX11_Shutdown();ImGui_ImplWin32_Shutdown();ImGui::DestroyContext();cleanup();DestroyWindow(win);UnregisterClass(wc.lpszClassName,inst);return 0;
}
