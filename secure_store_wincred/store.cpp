#include "platform.h"
#include "store.h"
#include "acme/_operating_system.h"
#include <wincred.h>
#include <bcrypt.h>
#include <shlobj.h>

#pragma comment(lib, "advapi32.lib")
#pragma comment(lib, "credui.lib")
#pragma comment(lib, "bcrypt.lib")
#pragma comment(lib, "shell32.lib")

namespace secure_store_wincred
{
   namespace
   {
      struct saved_credential
      {
         PCREDENTIALW value = nullptr;
         ~saved_credential()
         {
            if (!value) return;
            if (value->CredentialBlob)
               SecureZeroMemory(value->CredentialBlob, value->CredentialBlobSize);
            CredFree(value);
         }
      };

      bool interactive()
      {
         USEROBJECTFLAGS flags{};
         DWORD size = 0;
         return GetUserObjectInformationW(GetProcessWindowStation(), UOI_FLAGS, &flags, sizeof(flags), &size)
            && (flags.dwFlags & WSF_VISIBLE);
      }
   }

   bool store::read(const string & target, string & secret, string * account)
   {
      saved_credential saved;
      if (!CredReadW(::wstring(target), CRED_TYPE_GENERIC, 0, &saved.value))
      {
         if (GetLastError() == ERROR_NOT_FOUND) return false;
         throw ::exception(error_failed, "Cannot read Windows credential");
      }

      auto entry = saved.value;
      if (!entry->CredentialBlob || !entry->CredentialBlobSize) return false;
      // Preserve existing netnode login pairs (UTF-16) and OAuth tokens (UTF-8).
      if (account)
      {
         if (!entry->UserName || entry->CredentialBlobSize % sizeof(wchar_t)) return false;
         *account = string(entry->UserName);
         secret = string(::wstring((const wchar_t *)entry->CredentialBlob, entry->CredentialBlobSize / sizeof(wchar_t)));
      }
      else
         secret = string((const char *)entry->CredentialBlob, entry->CredentialBlobSize);
      return true;
   }

   bool store::write(const string & target, const string & secret, const string * account)
   {
      if (secret.is_empty() || secret.length() > CRED_MAX_CREDENTIAL_BLOB_SIZE) return false;
      ::wstring name(target), user, password;
      CREDENTIALW entry{};
      entry.Type = CRED_TYPE_GENERIC;
      entry.TargetName = name.get_buffer();
      entry.Persist = CRED_PERSIST_LOCAL_MACHINE;
      if (account)
      {
         user = *account;
         password = secret;
         entry.UserName = user.get_buffer();
         entry.CredentialBlob = (LPBYTE)password.get_buffer();
         entry.CredentialBlobSize = DWORD(password.length() * sizeof(wchar_t));
      }
      else
      {
         entry.CredentialBlob = (LPBYTE)secret.c_str();
         entry.CredentialBlobSize = DWORD(secret.length());
      }
      bool ok = entry.CredentialBlobSize <= CRED_MAX_CREDENTIAL_BLOB_SIZE && CredWriteW(&entry, 0);
      if (account) SecureZeroMemory(entry.CredentialBlob, entry.CredentialBlobSize);
      return ok;
   }

   void store::erase(const string & target)
   {
      if (!CredDeleteW(::wstring(target), CRED_TYPE_GENERIC, 0) && GetLastError() != ERROR_NOT_FOUND)
         throw ::exception(error_failed, "Cannot remove Windows credential");
   }

   bool store::confirm(const string & title, const string & message)
   {
      return interactive() && MessageBoxW(nullptr, ::wstring(message), ::wstring(title),
         MB_YESNO | MB_DEFBUTTON2 | MB_ICONQUESTION) == IDYES;
   }

   bool store::prompt(const string & target, const string & title, const string & message,
                      string & account, string & secret)
   {
      if (!interactive()) return false;
      ::wstring caption(title), description(message);
      CREDUI_INFOW ui{sizeof(ui)};
      ui.pszCaptionText = caption.c_str();
      ui.pszMessageText = description.c_str();
      wchar_t user[CREDUI_MAX_USERNAME_LENGTH + 1]{};
      wchar_t password[CREDUI_MAX_PASSWORD_LENGTH + 1]{};
      BOOL save = FALSE;
      auto status = CredUIPromptForCredentialsW(&ui, ::wstring(target), nullptr, 0,
         user, _countof(user), password, _countof(password), &save,
         CREDUI_FLAGS_GENERIC_CREDENTIALS | CREDUI_FLAGS_ALWAYS_SHOW_UI |
         CREDUI_FLAGS_DO_NOT_PERSIST | CREDUI_FLAGS_EXCLUDE_CERTIFICATES);
      if (status == NO_ERROR)
      {
         account = string(user);
         secret = string(password);
      }
      SecureZeroMemory(password, sizeof(password));
      return status == NO_ERROR;
   }

   void store::random_bytes(memory & bytes)
   {
      if (bytes.size() > 0xffffffffULL ||
          BCryptGenRandom(nullptr, bytes.data(), ULONG(bytes.size()), BCRYPT_USE_SYSTEM_PREFERRED_RNG) != 0)
         throw ::exception(error_failed, "Secure random generator unavailable");
   }

   ::file::path store::local_folder()
   {
      wchar_t folder[MAX_PATH]{};
      if (FAILED(SHGetFolderPathW(nullptr, CSIDL_LOCAL_APPDATA, nullptr, 0, folder)))
         throw ::exception(error_failed);
      return ::file::path(folder);
   }

   bool store::replace(const ::file::path & destination, const ::file::path & temporary)
   {
      return MoveFileExW(::wstring(temporary), ::wstring(destination),
         MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != FALSE;
   }
}
