// SPDX-License-Identifier: 0BSD
#pragma once
#include "../shared/PRINTEXAS/PRINTEXAS_FART_CUSTODY.hpp"
namespace PRINTEXAS::FART_RX {
// All paths must be caller-selected absolute paths in a trusted private directory.
// No overwrite, no default device, no automatic retry or publication.
// Native provider may use LAN transport. No direct network API.
struct ITEM { wchar_t name[ID_CAP]{}; CAPABILITIES caps{}; };
RESULT inspect_item(const wchar_t* device_id,const wchar_t* item_name,ITEM& out) noexcept;
// item_name is an explicit WIA full item name. Caller must persist intent first.
// The provider may return a format other than requested; actual format admission is separate.
RECEIPT acquire_bmp(ATTEMPT& attempt,const INVENTORY& inventory,const REQUEST& request,
 const wchar_t* item_name,const wchar_t* new_path) noexcept;
// Hash an existing local file with bounded memory; no write or deletion.
bool hash_file(const wchar_t* path,DIGEST& digest,U64& length,long& error) noexcept;
// Independent bounded sequential hash readback, no writes.
bool hash_file_bounded(const wchar_t* path,U64 cap,DIGEST& digest,U64& length,long& error) noexcept;
}
