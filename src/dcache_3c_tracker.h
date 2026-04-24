#ifndef __DCACHE_3C_TRACKER_H__
#define __DCACHE_3C_TRACKER_H__

#include "globals/global_defs.h"
#include "globals/global_types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum Dcache_3C_Miss_Type_enum {
  DCACHE_3C_MISS_NONE = 0,
  DCACHE_3C_MISS_COMPULSORY,
  DCACHE_3C_MISS_CAPACITY,
  DCACHE_3C_MISS_CONFLICT
} Dcache_3C_Miss_Type;

void dcache_3c_tracker_init(uns8 proc_id, uns cache_size, uns assoc, uns line_size);
Dcache_3C_Miss_Type dcache_3c_tracker_record_access(uns8 proc_id, Addr line_addr, Flag miss);

#ifdef __cplusplus
}
#endif

#endif
