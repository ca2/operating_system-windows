// From acme/filesystem/file/_.cpp by camilo on 2021-08-09 
// 03:09 BRT <3ThomasBorregaardSorensen
#include "platform.h"
#include "file_system.h"
#include "path_system.h"
#include "acme/exception/exception.h"

#include "acme/prototype/datetime/earth_time.h"
#include "acme/_operating_system.h"


namespace acme_windows
{


   file_system::file_system()
   {

   }


   file_system::~file_system()
   {


   }


   //::file::path file_system::module()
   //{

   //   ::file::path path;

   //   {

   //      wstring wstrPath;

   //      auto p = wstrPath.get_buffer(MAX_PATH * 16);

   //      if (!GetModuleFileNameW(nullptr, p, (DWORD)wstrPath.length()))
   //      {

   //         return "";

   //      }

   //      wstrPath.release_buffer();

   //      path = ::string(wstrPath);

   //   }

   //   return path;

   //}


   class ::time file_system::modification_time(const ::file::path & pathParam)
   {

      auto path = path_system()->defer_process_relative_path(pathParam);

      ::windows::file_instance fileinstance;

      // Directory handles require BACKUP_SEMANTICS. It also works for files
      // and is supported by Windows XP/ReactOS without newer API imports.
      if (!fileinstance.safe_create_file(path, GENERIC_READ, FILE_SHARE_READ, NULL,
         OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL))
      {

         auto lasterror = ::windows::get_last_error();

         ::windows::throw_file_last_error_exception(path, ::file::e_open_read, lasterror, "acme_windows::file_system::modification_time safe_create_file failed");

      }

      FILETIME ftWrite;

      fileinstance.get_file_time(nullptr, nullptr, &ftWrite);

      using time_type = class ::time;
      return time_type(as_file_time(ftWrite)) + ::time::local_offset();

   }


   void file_system::set_modification_time(const ::file::path & pathParam, const class ::time & time)
   {

      auto path = path_system()->defer_process_relative_path(pathParam);

      ::windows::file_instance fileinstance;

      if (!fileinstance.safe_create_file(path, GENERIC_WRITE, 0, NULL, OPEN_EXISTING, 0, NULL))
      {

         auto lasterror = ::windows::get_last_error();

         ::windows::throw_file_last_error_exception(path, ::file::e_open_write, lasterror, "acme_windows::file_system::set_modification_time safe_create_file failed");

      }

      // time already represents an absolute UTC instant; FILETIME uses UTC too.
      auto FILETIME = as_FILETIME(file_time(time));

      fileinstance.set_file_time(nullptr, nullptr, &FILETIME);
           
   }


   ::file::path file_system::time_put_contents(const ::file::path& pathFolder, const ::scoped_string & scopedstrPrefix, const ::scoped_string & scopedstrExtension, const ::scoped_string & scopedstr)
   {

      ::file::path path;

      ::i32 i = 0;

      while (true)
      {

         string strHexadecimal;

         strHexadecimal.formatf("%08x", i);

         path = pathFolder / (scopedstrPrefix + "-" + strHexadecimal + "." + scopedstrExtension);

         if (exists(path))
         {

            i++;

            continue;

         }

         put_contents(path, scopedstr);

         break;

      }

      return path;

   }


   void file_system::_erase(const ::file::path & pathParam)
   {

      auto path = path_system()->defer_process_relative_path(pathParam);

      ::delete_file(path);

   }


   string file_system::get_temporary_file_name(const scoped_string & scopedstrName, const scoped_string & scopedstrExtension)
   {

#ifdef WINDOWS

      WCHAR pPathBuffer[MAX_PATH * 16];

      ::u32 dwRetVal = GetTempPathW(sizeof(pPathBuffer) / sizeof(WCHAR), pPathBuffer);

      if (dwRetVal > sizeof(pPathBuffer) || (dwRetVal == 0))
      {

         auto lasterror = ::windows::get_last_error();

         //debug_print("GetTempPath failed (%d)\n", ::GetLastError());

         auto estatus = ::windows::last_error_status(lasterror);

         throw ::exception(estatus);

      }

#else
#define MAX_PATH_HERE 300
      ::i8 pPathBuffer[MAX_PATH_HERE * 16];

      strcpy(pPathBuffer, "/tmp/");

#endif

      ::file::path pathFolder(pPathBuffer);

      for (::i32 i = 0; i < 1000; i++)
      {

         ::file::path path;

         path = pathFolder;

         path /= scopedstrName;

         path /= ::as_string(i);

         path /= (string(scopedstrName) + "." + string(scopedstrExtension));

         if (!this->exists(path))
         {

            return ::transfer(path);

         }

      }

      throw ::exception(error_not_found);

      return string();

   }


//   void file_system::write_memory_to_file(FILE * file, const void * pdata, memsize nCount, memsize * puiWritten)
//   {
//
//#if OSBIT > 32
//
//      memsize pos = 0;
//
//      ::u32 dw = 0;
//
//      ::u32 dwWrite;
//
//      memsize uiWrittenTotal = 0;
//
//      while (pos < nCount)
//      {
//
//         dwWrite = (::u32)minimum(nCount - uiWrittenTotal, 0xffffffffu);
//
//         dw = (::u32)(fwrite(&((::u8 *)pdata)[pos], 1, dwWrite, file));
//
//
//         if (dw != dwWrite)
//         {
//
//            uiWrittenTotal += dw;
//
//            if (puiWritten != nullptr)
//            {
//
//               *puiWritten = uiWrittenTotal;
//
//            }
//
//            throw ::exception(error_io);
//
//         }
//
//         uiWrittenTotal += dw;
//
//         if (dw != dwWrite)
//         {
//
//            break;
//
//         }
//
//         pos += dw;
//
//      }
//
//      if (puiWritten != nullptr)
//      {
//
//         *puiWritten = uiWrittenTotal;
//
//      }
//
//      if (uiWrittenTotal != nCount)
//      {
//
//         throw ::exception(error_failed);
//
//      }
//
//      // return ::success;
//
//#else
//
//      ::u32 dw = 0;
//
//      dw = ::fwrite(pdata, 1, (size_t)nCount, file);
//
//      int_bool bOk = dw == nCount;
//
//      if (puiWritten != nullptr)
//      {
//
//         *puiWritten = dw;
//
//      }
//
//      if (!bOk)
//      {
//
//         throw ::exception(error_failed);
//
//      }
//
//      // return success;
//
//#endif
//
//   }



} // namespace acme_windows



