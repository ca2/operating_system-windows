//
//
//	   Main header for the file_watcher class. Declares all implementation
//	   classes to reduce compilation overhead.
//
//	   @author James Wynn
//	   @date 4/15/2009
//
//	   Copyright (c) 2009 James Wynn (james@jameswynn.com)
//
//	   Permission is hereby granted, free of charge, to any person obtaining a copy
//	   of this software and associated documentation files (the "Software"), to deal
//	   in the Software without restriction, including without limitation the rights
//	   to uxse, cxopy, mxodify, mxerge, pxublish, dxistribute, sxublicense, and/or sxell
//	   copies of the Software, and to permit persons to whom the Software is
//	   furnished to do so, topic to the following conditions:
//
//
#include "platform.h"
#include "file_watcher.h"
#include "acme/parallelization/happening.h"
#include "acme/filesystem/watcher/action.h"
#include "acme/filesystem/watcher/listener.h"
#include "acme/_operating_system.h"


namespace acme_windows
{


   /// Starts monitoring a directory.
   file_watch::file_watch()
   {


   }


   file_watch::~file_watch()
   {

      m_bStop = true;
      if (m_bReadPending)
      {
         // Cancellation is asynchronous. Keep the buffer and event alive until
         // the kernel retires the read, even if completion won the race.
         ::CancelIoEx(m_hDirectory, &m_overlapped);
         DWORD bytes = 0;
         ::GetOverlappedResult(m_hDirectory, &m_overlapped, &bytes, TRUE);
      }

      if (m_overlapped.hEvent)
      {
         ::CloseHandle(m_overlapped.hEvent);
      }

      if (m_hDirectory != INVALID_HANDLE_VALUE)
      {

         CloseHandle(m_hDirectory);

         m_hDirectory = INVALID_HANDLE_VALUE;

      }

   }


   bool file_watch::open(const ::file::path & pathFolder, bool bRecursive)
   {

      if (m_hDirectory != INVALID_HANDLE_VALUE || !watch::open(pathFolder, bRecursive))
      {

         return false;

      }

      wstring wstrFolder(pathFolder);

      m_hDirectory = CreateFileW(wstrFolder, FILE_LIST_DIRECTORY,
                                 FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                                 OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OVERLAPPED, nullptr);

#ifndef __REACTOS__
      ::u32 dwLen = GetFinalPathNameByHandleW(m_hDirectory, nullptr, 0, 0);

      if (dwLen > 0)
      {

         wstring wstr;

         auto pwsz = wstr.get_buffer(dwLen + 1);

         if (GetFinalPathNameByHandleW(m_hDirectory, pwsz, dwLen + 1, 0) > 0)
         {

            CloseHandle(m_hDirectory);

            m_hDirectory = CreateFileW(pwsz, FILE_LIST_DIRECTORY,
                                       FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                                       OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OVERLAPPED, nullptr);

         }


      }

#endif

      if (m_hDirectory == INVALID_HANDLE_VALUE)
      {

         return false;

      }

      m_overlapped.hEvent = CreateEvent(nullptr, true, false, nullptr);

      if (!m_overlapped.hEvent)
      {
         return false;
      }

      m_dwNotify = FILE_NOTIFY_CHANGE_CREATION
                   | FILE_NOTIFY_CHANGE_SIZE
                   | FILE_NOTIFY_CHANGE_FILE_NAME
                   | FILE_NOTIFY_CHANGE_LAST_WRITE;

      m_bRecursive = bRecursive;

      m_bStop = false;

      return true;

   }


   void file_watch::dispatch_changes(DWORD bytesTransferred)
   {
      DWORD offset = 0;
      while (offset < bytesTransferred)
      {
         auto pNotify = reinterpret_cast<const FILE_NOTIFY_INFORMATION *>(&m_buffer[offset]);

         wstring wstrFile(pNotify->FileName, pNotify->FileNameLength / sizeof(WCHAR));

         string strFile = wstrFile;

         ULONG ulAction = pNotify->Action;

         ::file::action action;

         action.m_pfilewatch = this;

         //action.m_pfilewatch = this->m_pfilewatch;

         action.m_pathFolder = this->m_pathFolder;

         action.m_pathFile = strFile;

         ::file::enum_action eaction = ::file::e_action_none;

         switch (ulAction)
         {
         case FILE_ACTION_RENAMED_NEW_NAME:
         case FILE_ACTION_ADDED:
            eaction = ::file::e_action_add;
            break;
         case FILE_ACTION_RENAMED_OLD_NAME:
         case FILE_ACTION_REMOVED:
            eaction = ::file::e_action_delete;
            break;
         case FILE_ACTION_MODIFIED:
            eaction = ::file::e_action_modify;
            break;
         };

         action.m_eaction = eaction;

         this->handle_action(&action);

         if (!pNotify->NextEntryOffset)
         {
            break;
         }
         offset += pNotify->NextEntryOffset;
      }
   }


   bool file_watch::file_watch_step()
   {
      if (m_bStop || !m_overlapped.hEvent)
      {
         return false;
      }

      // Only the watcher thread submits reads. A timeout or another directory's
      // event is not completion of this directory's outstanding read.
      if (m_bReadPending)
      {
         DWORD bytes = 0;
         const BOOL completed = ::GetOverlappedResult(m_hDirectory, &m_overlapped, &bytes, FALSE);
         if (!completed && ::GetLastError() == ERROR_IO_INCOMPLETE)
         {
            return true;
         }

         m_bReadPending = false;
         if (completed && bytes)
         {
            dispatch_changes(bytes);
         }
      }

      if (m_bStop)
      {
         return false;
      }

      HANDLE eventHandle = m_overlapped.hEvent;
      m_overlapped = {};
      m_overlapped.hEvent = eventHandle;
      ::ResetEvent(eventHandle);
      m_bReadPending = ::ReadDirectoryChangesW(m_hDirectory, m_buffer, sizeof(m_buffer),
         m_bRecursive, m_dwNotify, nullptr, &m_overlapped, nullptr) != FALSE;
      return m_bReadPending;
   }


   file_watcher::file_watcher()
   {

   }


   file_watcher::~file_watcher()
   {

      m_watchset.clear();

   }


   bool file_watcher::file_watcher_step()
   {

      // Hold the watches through dispatch and the wait. Listeners may unregister
      // themselves, so don't call them under the watch-set lock.
      ::array_base < ::pointer < ::file::watch > > watches;
      {
         _synchronous_lock lock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
         for (auto & item : m_watchset)
         {
            if (::is_set(item.item()))
            {
               watches.add(item.item());
            }
         }
      }

      if (watches.is_empty() || !::task_get_run())
      {
         return false;
      }

      HANDLE events[MAXIMUM_WAIT_OBJECTS - 1];
      DWORD count = 0;
      for (auto & watch : watches)
      {
         if (watch->file_watch_step() && count < MAXIMUM_WAIT_OBJECTS - 1)
         {
            auto nativeWatch = dynamic_cast<file_watch *>(watch.m_p);
            if (nativeWatch && nativeWatch->m_bReadPending)
            {
               events[count++] = nativeWatch->m_overlapped.hEvent;
            }
         }
      }

      // Also service newly added watches and sets larger than the Win32 wait limit.
      ::MsgWaitForMultipleObjectsEx(count, events, 500, QS_ALLINPUT, MWMO_ALERTABLE);

      ::task_iteration();

      return true;

   }


} // namespace acme_windows
