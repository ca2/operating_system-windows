//
// macos/nano/_nano.cpp by camilo on 26/07/2023 22:17 <3ThomasBorregaardSorensen!!
//
#include "platform.h"
#include "audio.h"



__FACTORY_EXPORT void nano_audio_windows_factory(::factory::factory * pfactory)
{

   pfactory->add_factory_item<::windows::nano::audio::audio, ::nano::audio::audio>();

}



