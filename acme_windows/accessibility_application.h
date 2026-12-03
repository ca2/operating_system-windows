#pragma once


#include "acme/accessibility/application.h"


namespace acme_windows
{


   class CLASS_DECL_ACME_WINDOWS accessibility_application :
      virtual public ::accessibility::application
   {
   public:


      accessibility_application();
      ~accessibility_application() override;


      void open_by_module_path(const ::scoped_string & scopedstr) override;

      void open_by_app_id(const ::scoped_string & scopedstrRepos,
                          const ::scoped_string & scopedstrApp) override;

      void post_close() override;

      void post_exit() override;

      ::e_status post_and_wait_to_exit(const class ::time & timeTimeout) override;

      ::e_status force_exit(const class ::time & timeTimeout) override;


   protected:

      ::process_identifier_array collect_target_process_identifiers();

   };


} // namespace acme_windows
