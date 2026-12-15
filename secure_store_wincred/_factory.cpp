#include "platform.h"
#include "store.h"

__FACTORY_EXPORT void secure_store_wincred_factory(::factory::factory * factory)
{
   factory->add_factory_item<::secure_store_wincred::store, ::secure_store::store>();
}
