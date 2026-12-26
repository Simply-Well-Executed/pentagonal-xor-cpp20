// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_FART_TERMINAL.hpp"
namespace PRINTEXAS::FART_RX {
// Explicit opt-in API only. Legacy acquire_bmp lacks durable intent parameters
// and remains fail-closed. Cancellation event must be a manual-reset event,
// initially nonsignaled, owned by caller and kept valid for the call.
// COMPLETE refers to original provider bytes, not verified BMP pixel format.
TERMINAL acquire_bmp_authorized(ATTEMPT& attempt,const INVENTORY& inventory,const REQUEST& request,
 const wchar_t* item,const wchar_t* directory,const wchar_t* output,U64 cap,HANDLE cancel_event) noexcept;
// Provider-original leaves the current WIA format property unchanged.
// It does not promise raw sensor data or a specific encoded file format.
TERMINAL acquire_authorized(ATTEMPT& attempt,const INVENTORY& inventory,const REQUEST& request,
 const wchar_t* item,const wchar_t* directory,const wchar_t* output,U64 cap,HANDLE cancel_event,CAPTURE_MODE mode) noexcept;
}
