// Copyright (C) 2009,2010,2011,2012 GlavSoft LLC.
// All rights reserved.
//
//-------------------------------------------------------------------------
// This file is part of the T i g h t V N C software.  Please visit our Web site:
//
//                       http://www.t i g h t v n c.com/
//
// This program is free software; you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation; either version 2 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License along
// with this program; if not, w_rite to the Free Software Foundation, Inc.,
// 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
//-------------------------------------------------------------------------
//
#include "platform.h"
//#include "subsystem_windows/_common_header.h"
#include "PipeServer.h"
#include "DynamicLibrary.h"
#include "File.h"
#include "acme/platform/node.h"
#include "subsystem/platform/Exception.h"
//#include "Environment.h"

namespace subsystem_windows
{
   pointer < ::subsystem_windows::DynamicLibrary> PipeServer::s_pdynamiclibraryKernel32;

   pGetNamedPipeClientProcessId PipeServer::s_GetNamedPipeClientProcessId = 0;
   bool PipeServer::s_bInitialized = false;

   PipeServer::PipeServer()
   : //m_milliseconds(0),
     //m_serverPipe(INVALID_HANDLE_VALUE),
     m_bufferSize(0)
   {


   }

      PipeServer::~PipeServer()
      {
         close(); 
      
      }


   void PipeServer::initialize_pipe_server(
      const scoped_string& scopedstrName,
      ::u32 bufferSize, 
      ::subsystem::SecurityAttributesInterface* secAttr,
      const class ::time & timeTimeout)
   {
   //
   // }
   //
   //
   // const ::scoped_string & scopedstrName, ::u32 bufferSize,
   //                        ::subsystem::SecurityAttributesInterface *secAttr,
   //                        DWORD milliseconds)
    m_timeTimeout = timeTimeout;
     m_psecurityattributes = secAttr;
     //m_serverPipe(INVALID_HANDLE_VALUE),
     m_bufferSize = bufferSize;
   //{
      if (!s_bInitialized) {
         s_initialize();
      }

      m_pipeName.format("\\\\.\\pipe\\{}", scopedstrName);

      createServerPipe();
   }

   void PipeServer::createServerPipe()
   {
      DWORD openMode = PIPE_ACCESS_DUPLEX |         // read/write access
                       FILE_FLAG_OVERLAPPED;        // overlapped mode

      DWORD pipeMode = PIPE_TYPE_BYTE |             // scopedstrMessage type pipe
                       PIPE_READMODE_BYTE |         // scopedstrMessage-read mode
                       PIPE_WAIT;                   // blocking mode
      if (::system()->node()->_windows_isVistaOrLater()) {
         pipeMode |= PIPE_REJECT_REMOTE_CLIENTS;     // local only
      }

      ::wstring wstrPipeName(m_pipeName);

      auto pszPipeName = wstrPipeName.c_str();

      auto handle = CreateNamedPipe(pszPipeName,   // pipe name
                                     openMode,
                                     pipeMode,
                                     PIPE_UNLIMITED_INSTANCES, // max. instances
                                     m_bufferSize,             // output buffer size
                                     m_bufferSize,             // input buffer size
                                     0,                        // client time-out
                                     m_psecurityattributes != 0 ?          // security attributes
                                     m_psecurityattributes->_getSecurityAttributes() : 0
                                     );
      if (handle == INVALID_HANDLE_VALUE) {
         ::string errMess;
         errMess.formatf("CreateNamedPipe failed, error code = {}", GetLastError());
         throw ::subsystem::Exception(errMess);
      }
      construct_newø(m_pfileServerPipe);
      m_pfileServerPipe->m_handle = handle;
   }

   ::pointer < ::subsystem::NamedPipeInterface > PipeServer::accept()
   {
      if (!m_pfileServerPipe || m_pfileServerPipe->m_handle == INVALID_HANDLE_VALUE) {
         createServerPipe();
      }

      OVERLAPPED overlapped;
      memset(&overlapped, 0, sizeof(OVERLAPPED));
      overlapped.hEvent = m_happening.m_handle;

      if (::ConnectNamedPipe(m_pfileServerPipe->m_handle, &overlapped)) {
         // In success the overlapped ConnectNamedPipe() function must
         // return zero.
         auto lasterror = ::windows::last_error();
         ::string errMess;
         errMess.format("ConnectNamedPipe failed, error code = {}", lasterror.m_uLastError);
         throw ::subsystem::Exception(errMess);
      } else {
         auto lasterror = ::windows::last_error();
         switch(lasterror.m_uLastError) {
            case ERROR_PIPE_CONNECTED:
               break;
            case ERROR_IO_PENDING:
            {
               m_happening._wait(m_timeTimeout);
               DWORD cbRet = 0; // Fake
               auto h = m_pfileServerPipe->m_handle;
               if (!GetOverlappedResult(h, &overlapped, &cbRet, FALSE)) {
                  auto lasterror = ::windows::last_error();
                  ::string errMess;
                  errMess.format("GetOverlappedResult() failed after the "
                                 "ConnectNamedPipe() call, error code = {}", lasterror.m_uLastError);
                  throw ::subsystem::Exception(errMess);
               }
            }
               break;
            default:
               ::string errMess;
               errMess.format("ConnectNamedPipe failed, error code = {}", lasterror.m_uLastError);
               throw ::subsystem::Exception(errMess);
         }
      }

      if (!checkOtherSideBinaryName(m_pfileServerPipe)) {
         throw ::subsystem::Exception("Pipe client process filename differs from current process");
      }

      // delete is inside ~NamedPipeTransport()
      auto pnamedpipe = createø < ::subsystem::NamedPipeInterface>();

      pnamedpipe->initialize_named_pipe(m_pfileServerPipe, m_bufferSize, true);

      m_pfileServerPipe.release();

      return pnamedpipe;
   }

   void PipeServer::close()
   {
      /*if (m_isConnected) {
        if (DisconnectNamedPipe(hPipe)) {
          m_isConnected = false;
        } else {
          auto lasterror = ::windows::last_error();
          ::string errMess;
          errMess.formatf("DisconnectNamedPipe failed, error code = {}", errCode);
          throw ::subsystem::Exception(errMess);
        }
      }*/
      m_happening.set_happening();
   }



   void PipeServer::closeConnection()
   {
   }

   void PipeServer::waitForConnect(DWORD milliseconds)
   {
   }

   void PipeServer::s_initialize()
   {
      if (!::system()->node()->_windows_isVistaOrLater()) {
         return;
      }
      try {

         REFDBG_SYSTEM();

         ::system()->platform_application()->construct_newø(s_pdynamiclibraryKernel32);
         s_pdynamiclibraryKernel32->initialize_dynamic_library("Kernel32.dll");
         s_GetNamedPipeClientProcessId = (pGetNamedPipeClientProcessId)s_pdynamiclibraryKernel32->getProcAddress("GetNamedPipeClientProcessId");
      }
      catch (...) {
         return;
      }
      s_bInitialized = true;
   }

   bool PipeServer::checkOtherSideBinaryName(::subsystem::FileInterface * pfilePipe)
   {
      if (!s_bInitialized)
         return true;

      ULONG pid;

      auto pfilePipeWin32 = pfilePipe->impl<::subsystem_windows::File>();

      // Vista or higher
      if (!s_GetNamedPipeClientProcessId(pfilePipeWin32->m_handle, &pid)) {
         return true;
      }

      WCHAR clientName[MAX_PATH] = {};
      WCHAR serverName[MAX_PATH] = {};

      HANDLE client = OpenProcess(PROCESS_QUERY_INFORMATION, false, pid);
      if (0 == client) {
         return true;
      }

      if (0 == GetProcessImageFileNameW(client, clientName, sizeof(clientName))) {
         CloseHandle(client);
         return true;
      }
      CloseHandle(client);

      HANDLE server = GetCurrentProcess();
      if (0 == server) {
         return true;
      }
      if (0 == GetProcessImageFileNameW(server, serverName, sizeof(serverName))) {
         CloseHandle(server);
         return true;
      }
      CloseHandle(server);

      if (platform_application()->check_pipe_node_client_executable_paths(serverName, clientName))
      {
         return true;
      }
      return false;
   }
} // namespace subsystem_windows

