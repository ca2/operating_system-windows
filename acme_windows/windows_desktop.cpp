#include "platform.h"
#include "accessibility_application.h"
#include "acme/constant/user_message.h"
#include "acme/filesystem/filesystem/directory_system.h"
#include "acme/filesystem/filesystem/path_system.h"
#include "acme/parallelization/task.h"
#include "acme/platform/node.h"
#include "acme/_operating_system.h"
//#include "WindowsDesktop1.h"

#define MAX_LOADSTRING 100

// Global Variables:
HINSTANCE hInst;                                // current instance
WCHAR szTitle[MAX_LOADSTRING];                  // The title bar text
//WCHAR szWindowClass[MAX_LOADSTRING];            // the main window class name

// Forward declarations of functions included in this code module:
CLASS_DECL_ACME_WINDOWS ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, ::i32);
LRESULT CALLBACK    WndProc(HWND, ::u32, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, ::u32, WPARAM, LPARAM);

////::i32 APIENTRY wWinMain(_In_ HINSTANCE hInstance,
////   _In_opt_ HINSTANCE hPrevInstance,
////   _In_ LPWSTR    lpCmdLine,
////   _In_ ::i32       nCmdShow)
//   ::i32 windows_desktop1_main(HINSTANCE hInstance,::i32       nCmdShow)
//{
//   //__UNREFERENCED_PARAMETER(hPrevInstance);
//   //__UNREFERENCED_PARAMETER(lpCmdLine);
//
//   // TODO: Place code here.
//
//   // Initialize global strings
//   wcscpy(szTitle, L"123");
//   //wcscpy(szWindowClass, );
//   MyRegisterClass(hInstance);
//
//   // Perform application initialization:
//   if (!InitInstance(hInstance, nCmdShow))
//   {
//      return false;
//   }
//
//   //HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_WINDOWSDESKTOP1));
//
//   MSG msg;
//
//   // Main message loop:
//   while (mq_get_message(&msg, nullptr, 0, 0))
//   {
//      //if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
//      {
//         TranslateMessage(&msg);
//         DispatchMessage(&msg);
//      }
//   }
//
//   return (::i32)msg.wParam;
//}
//


//
//  FUNCTION: MyRegisterClass()
//
//  PURPOSE: Registers the window class.
//
//  WNDPROC get_window_procedure();
CLASS_DECL_ACME_WINDOWS ATOM MyRegisterClass(HINSTANCE hInstance)
{
   WNDCLASSEXW wcex = {};

   wcex.cbSize = sizeof(WNDCLASSEX);

   wcex.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
   wcex.lpfnWndProc = WndProc;
   //wcex.lpfnWndProc = get_window_procedure();
   wcex.cbClsExtra = 0;
   wcex.cbWndExtra = 40;
   wcex.hInstance = hInstance;
   //wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_WINDOWSDESKTOP1));
    //wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
   wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW);
   //wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_WINDOWSDESKTOP1);
   wcex.lpszClassName = L"WindowsDestkop1";
   //wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

   return RegisterClassExW(&wcex);
}

//
//   FUNCTION: InitInstance(HINSTANCE, ::i32)
//
//   PURPOSE: Saves instance handle and creates main window
//
//   COMMENTS:
//
//        In this function, we save the instance handle in a global variable and
//        create and display the main program window.
//
//BOOL InitInstance(HINSTANCE hInstance, ::i32 nCmdShow)
//{
//   hInst = hInstance; // Store instance handle in our global variable
//
//   HWND hWnd = CreateWindowW(L"WindowsDestkop1", szTitle, WS_OVERLAPPED,
//      CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInstance, nullptr);
//
//   if (!hWnd)
//   {
//      return false;
//   }
//
//   XXXShowWindow(hWnd, nCmdShow);
//   UpdateWindow(hWnd);
//
//   return true;
//}

//
//  FUNCTION: WndProc(HWND, ::u32, WPARAM, LPARAM)
//
//  PURPOSE: Processes messages for the main window.
//
//  ::user::e_message_command  - process the application menu
//  ::user::e_message_paint    - Paint the main window
//  ::user::e_message_destroy  - post a quit message and return
//
//
LRESULT CALLBACK WndProc(HWND hWnd, ::u32 message, WPARAM wParam, LPARAM lParam)
{
   switch (message)
   {

   //case ::user::e_message_paint:
   //{
   //   PAINTSTRUCT ps;
   //   HDC hdc = BeginPaint(hWnd, &ps);
   //   // TODO: Add any drawing code that uses hdc here...
   //   EndPaint(hWnd, &ps);
   //}
   break;
   case ::user::e_message_destroy:
      PostQuitMessage(0);
      break;
   default:
      return DefWindowProc(hWnd, message, wParam, lParam);
   }
   return 0;
}

// Message handler for about box.
INT_PTR CALLBACK About(HWND hDlg, ::u32 message, WPARAM wParam, LPARAM lParam)
{
   
   __UNREFERENCED_PARAMETER(lParam);

   switch (message)
   {
   case WM_INITDIALOG:
      return (INT_PTR)true;

   case ::user::e_message_command:
      if (LOWORD(wParam) == e_dialog_result_ok || LOWORD(wParam) == e_dialog_result_cancel)
      {
         EndDialog(hDlg, LOWORD(wParam));
         return (INT_PTR)true;
      }
      break;
   }
   return (INT_PTR)false;
}


namespace acme_windows
{


   namespace
   {


      struct enum_process_windows_data
      {

         DWORD    m_dwProcessId;
         bool     m_bPostApplicationExit;
         bool     m_bPostClose;

      };


      BOOL CALLBACK enum_process_windows_post_exit(HWND hwnd, LPARAM lParam)
      {

         auto * pdata = reinterpret_cast<enum_process_windows_data *>(lParam);

         DWORD dwWindowPid = 0;

         ::GetWindowThreadProcessId(hwnd, &dwWindowPid);

         if (dwWindowPid == pdata->m_dwProcessId)
         {

            if (pdata->m_bPostApplicationExit)
            {

               ::PostMessageW(hwnd, ::user::e_message_application_exit, 0, 0);

            }

            if (pdata->m_bPostClose)
            {

               ::PostMessageW(hwnd, WM_CLOSE, 0, 0);

            }

         }

         return TRUE;

      }


      bool is_windows_process_alive(DWORD dwPid)
      {

         if (dwPid == 0)
         {

            return false;

         }

         HANDLE hProcess = ::OpenProcess(SYNCHRONIZE, FALSE, dwPid);

         if (hProcess == nullptr)
         {

            DWORD dwError = ::GetLastError();

            return dwError == ERROR_ACCESS_DENIED;

         }

         DWORD dwWait = ::WaitForSingleObject(hProcess, 0);

         ::CloseHandle(hProcess);

         return dwWait == WAIT_TIMEOUT;

      }


      ::string normalize_windows_path_prefix(const ::file::path & path)
      {

         ::string str(path);

         str.find_replace("/", "\\");

         str.trim_right("\\");

         return str;

      }


      bool windows_path_is_inside_folder(const ::file::path & pathCandidate, const ::string & strNormalizedFolder)
      {

         if (pathCandidate.is_empty() || strNormalizedFolder.is_empty())
         {

            return false;

         }

         ::string strCandidate(pathCandidate);

         strCandidate.find_replace("/", "\\");

         if (!strCandidate.case_insensitive_begins(strNormalizedFolder))
         {

            return false;

         }

         auto lenFolder = strNormalizedFolder.length();

         return strCandidate.length() == lenFolder
                || strCandidate[lenFolder] == '\\';

      }


   } // namespace


   accessibility_application::accessibility_application()
   {

   }


   accessibility_application::~accessibility_application()
   {

   }


   ::process_identifier_array accessibility_application::collect_target_process_identifiers()
   {

      ::process_identifier_array pidaResult;

      DWORD dwCurrentPid = ::GetCurrentProcessId();

      auto addUniqueAlivePid = [&](::process_identifier pid)
      {

         if (pid <= 0 || (DWORD)pid == dwCurrentPid)
         {

            return;

         }

         if (pidaResult.contains(pid))
         {

            return;

         }

         if (is_windows_process_alive((DWORD)pid))
         {

            pidaResult.add(pid);

         }

      };

      if (m_processidentifier > 0)
      {

         addUniqueAlivePid(m_processidentifier);

      }

      if (m_strRepos.has_character() && m_strApp.has_character())
      {

         for (bool bSingleExecutable : { false, true })
         {

            auto pathExe = node()->get_executable_path_by_app_id(m_strRepos, m_strApp, bSingleExecutable);

            if (pathExe.has_character())
            {

               auto pidaExe = node()->module_path_processes_identifiers(pathExe, false);

               for (auto pid : pidaExe)
               {

                  addUniqueAlivePid(pid);

               }

            }

         }

         ::file::path pathBin = directory_system()->home() / "application" / m_strRepos / m_strApp / "binary";

         ::file::path pathBinReal = path_system()->real_path(pathBin);

         ::string strBinPrefix = normalize_windows_path_prefix(
            pathBinReal.has_character() ? pathBinReal : pathBin);

         if (strBinPrefix.has_character())
         {

            auto pidaAll = node()->processes_identifiers();

            for (auto pid : pidaAll)
            {

               if (pid <= 0 || (DWORD)pid == dwCurrentPid || pidaResult.contains(pid))
               {

                  continue;

               }

               auto pathProcExe = node()->process_identifier_module_path(pid);

               if (windows_path_is_inside_folder(pathProcExe, strBinPrefix))
               {

                  addUniqueAlivePid(pid);

                  continue;

               }

               auto pathaModules = node()->process_identifier_modules_paths(pid);

               for (auto & pathMod : pathaModules)
               {

                  if (windows_path_is_inside_folder(pathMod, strBinPrefix))
                  {

                     addUniqueAlivePid(pid);

                     break;

                  }

               }

            }

         }

      }

      return ::transfer(pidaResult);

   }


   void accessibility_application::open_by_module_path(const ::scoped_string & scopedstr)
   {

      auto pida = node()->module_path_processes_identifiers(scopedstr, false);

      if (pida.has_element())
      {

         m_processidentifier = pida.first();

      }

   }


   void accessibility_application::open_by_app_id(const ::scoped_string & scopedstrRepos,
                                                  const ::scoped_string & scopedstrApp)
   {

      ::accessibility::application::open_by_app_id(scopedstrRepos, scopedstrApp);

      auto pida = collect_target_process_identifiers();

      if (pida.has_element())
      {

         m_processidentifier = pida.first();

      }

   }


   void accessibility_application::post_close()
   {

      auto pida = collect_target_process_identifiers();

      for (auto pid : pida)
      {

         enum_process_windows_data data{ (DWORD)pid, false, true };

         ::EnumWindows(enum_process_windows_post_exit, reinterpret_cast<LPARAM>(&data));

      }

   }


   void accessibility_application::post_exit()
   {

      auto pida = collect_target_process_identifiers();

      for (auto pid : pida)
      {

         enum_process_windows_data data{ (DWORD)pid, true, true };

         ::EnumWindows(enum_process_windows_post_exit, reinterpret_cast<LPARAM>(&data));

      }

   }


   ::e_status accessibility_application::post_and_wait_to_exit(const class ::time & timeTimeout)
   {

      auto pida = collect_target_process_identifiers();

      if (pida.is_empty())
      {

         return ::success;

      }

      ::array<HANDLE> handlea;

      for (auto pid : pida)
      {

         HANDLE hProcess = ::OpenProcess(SYNCHRONIZE, FALSE, (DWORD)pid);

         if (hProcess != nullptr)
         {

            handlea.add(hProcess);

         }

         enum_process_windows_data data{ (DWORD)pid, true, true };

         ::EnumWindows(enum_process_windows_post_exit, reinterpret_cast<LPARAM>(&data));

      }

      class ::time timeStart;

      timeStart.Now();

      bool bExited = false;

      while (true)
      {

         bool bAllSignaled = true;

         for (auto hProcess : handlea)
         {

            if (::WaitForSingleObject(hProcess, 0) != WAIT_OBJECT_0)
            {

               bAllSignaled = false;

               break;

            }

         }

         if (bAllSignaled && collect_target_process_identifiers().is_empty())
         {

            bExited = true;

            break;

         }

         if (timeStart.elapsed() >= timeTimeout)
         {

            break;

         }

         preempt(100_ms);

      }

      for (auto hProcess : handlea)
      {

         ::CloseHandle(hProcess);

      }

      if (bExited || collect_target_process_identifiers().is_empty())
      {

         return ::success;

      }

      return error_timeout;

   }


   ::e_status accessibility_application::force_exit(const class ::time & timeTimeout)
   {

      auto pida = collect_target_process_identifiers();

      if (pida.is_empty())
      {

         return ::success;

      }

      ::array<HANDLE> handlea;

      bool bAnyTerminateFailed = false;

      for (auto pid : pida)
      {

         HANDLE hProcess = ::OpenProcess(PROCESS_TERMINATE | SYNCHRONIZE, FALSE, (DWORD)pid);

         if (hProcess != nullptr)
         {

            if (!::TerminateProcess(hProcess, 1)
                && ::WaitForSingleObject(hProcess, 0) != WAIT_OBJECT_0)
            {

               bAnyTerminateFailed = true;

            }

            handlea.add(hProcess);

         }
         else if (::GetLastError() != ERROR_INVALID_PARAMETER)
         {

            bAnyTerminateFailed = true;

         }

      }

      class ::time timeStart;

      timeStart.Now();

      bool bExited = false;

      while (true)
      {

         bool bAllSignaled = true;

         for (auto hProcess : handlea)
         {

            if (::WaitForSingleObject(hProcess, 0) != WAIT_OBJECT_0)
            {

               bAllSignaled = false;

               break;

            }

         }

         if (bAllSignaled && collect_target_process_identifiers().is_empty())
         {

            bExited = true;

            break;

         }

         if (timeStart.elapsed() >= timeTimeout)
         {

            break;

         }

         preempt(100_ms);

      }

      for (auto hProcess : handlea)
      {

         ::CloseHandle(hProcess);

      }

      if (bExited || collect_target_process_identifiers().is_empty())
      {

         return ::success;

      }

      return bAnyTerminateFailed ? error_failed : error_timeout;

   }


} // namespace acme_windows
