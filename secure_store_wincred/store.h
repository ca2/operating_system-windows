#pragma once

#include "apex/secure_store/store.h"

namespace secure_store_wincred
{
   class store : public ::secure_store::store
   {
   public:
      bool read(const string & target, string & secret, string * account) override;
      bool write(const string & target, const string & secret, const string * account) override;
      void erase(const string & target) override;
      bool confirm(const string & title, const string & message) override;
      bool prompt(const string & target, const string & title, const string & message,
                  string & account, string & secret) override;
      void random_bytes(memory & bytes) override;
      ::file::path local_folder() override;
      bool replace(const ::file::path & destination, const ::file::path & temporary) override;
   };
}
