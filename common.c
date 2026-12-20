#define false 0
#define true 1

typedef int8_t    I8;
typedef int16_t   I16;
typedef int32_t   I32;
typedef int64_t   I64;

typedef int8_t    B8;
typedef int16_t   B16;
typedef int32_t   B32;
typedef int64_t   B64;

typedef uint8_t   U8;
typedef uint16_t  U16;
typedef uint32_t  U32;
typedef uint64_t  U64;

typedef float    F32;
typedef double   F64;

typedef size_t    Umi; // unsigned memory index
typedef ssize_t   Smi; //   signed memory index
typedef uintptr_t Ump; // unsigned memory pointer
typedef intptr_t  Smp; //   signed memory pointer
typedef off_t     Off; /* Type of file sizes and offsets.  */

typedef  char       C8;
typedef const char* Cstr;
typedef struct Str_View Str_View;
struct Str_View {
  Cstr base;
  Umi  length;
};

#define I64_MAX INT64_MAX
#define I64_MIN INT64_MIN
#define I32_MAX INT32_MAX
#define I32_MIN INT32_MIN
#define I16_MAX INT16_MAX
#define I16_MIN INT16_MIN
#define I8_MAX  INT8_MAX
#define I8_MIN  INT8_MIN

#define F64_EXP 11
#define F64_MAN 52
#define F32_EXP 8
#define F32_MAN 23

#define KB(a) ((a)*1024llu)
#define MB(a) (KB(a)*1024llu)
#define GB(a) (MB(a)*1024llu)
#define TB(a) (GB(a)*1024llu)

#define has_flag(value, flag) ((value & flag) != 0)

void* xmalloc(Umi num_bytes) {
  void* ptr = malloc(num_bytes);
  if (!ptr) {
    perror("xmalloc failed");
    exit(1);
  }
  return ptr;
}

void* xcalloc(Umi size, Umi length) {
  void* ptr = calloc(size, length);
  if (!ptr) {
    perror("xcalloc failed");
    exit(1);
  }
  return ptr;
}

U64 bit_width(U64 x) {
  U64 w = 0;
  if (x >= (1ULL << 32)) { w += 32; x >>= 32; }
  if (x >= (1ULL << 16)) { w += 16; x >>= 16; }
  if (x >= (1ULL << 8))  { w += 8;  x >>= 8;  }
  if (x >= (1ULL << 4))  { w += 4;  x >>= 4;  }
  if (x >= (1ULL << 2))  { w += 2;  x >>= 2;  }
  if (x >= (1ULL << 1))  { w += 1;           }
  return w + 1;
}

I64 bits_max(I16 bits) {
  return (1LL << (bits-1)) - 1;
}

I64 bits_min(I16 bits) {
  return -(1LL << (bits-1));
}

I64 bits_convert(I64 x, I16 bits) {
  if (bits == 64) return x;

  U64 mask = (1ULL << bits) - 1;

  U64 value = (U64)x & mask;

  if (value & (1ULL << (bits - 1))) {
    value |= ~mask;
  }

  return (I64)value;
}

I16 bits_needed(I64 min, I64 max) {
  if (min >= 0) {
    return bit_width((U64)max) + 1;
  }

  if (min == I64_MIN) {
    return 64;
  }
  if (max <= 0) {
    U64 x = (U64)(-min);
    return bit_width(x - 1) + 1;
  }

  U64 a = (U64)max;
  U64 b = (U64)(-min);
  U64 w = bit_width(a);
  U64 v = bit_width(b - 1);
  return (w > v ? w : v) + 1;
}

U64 bits_or_range(U64 lo, U64 hi) {
  if (lo == hi) return lo;

  U64 diff = lo ^ hi;
  U64 width = bit_width(diff);

  U64 mask;
  if (width == 64) {
    mask = ~0ULL;
  } else {
    mask = (1ULL << width) - 1;
  }

  return hi | mask;
}

// NOTE: IEEE-754 ordered keys.
// Bijection between raw bit patterns and I64 such that signed
// key order equals the float total order:
//   -NaN < -inf < ... < -0 < +0 < ... < +inf < +NaN
// For width W keys live in [-2^(W-1), 2^(W-1)).
U64 float_bits_of_f64(F64 x) {
  U64 bits = 0;
  memcpy(&bits, &x, sizeof(bits));
  return bits;
}

F64 float_f64_of_bits(U64 bits) {
  F64 x = 0;
  memcpy(&x, &bits, sizeof(x));
  return x;
}

U64 float_bits_of_f32(F32 x) {
  U32 bits = 0;
  memcpy(&bits, &x, sizeof(bits));
  return bits;
}

F32 float_f32_of_bits(U64 bits) {
  U32 raw = (U32)bits;
  F32 x = 0;
  memcpy(&x, &raw, sizeof(x));
  return x;
}

U64 float_key_of_bits(U64 bits, I16 width) {
  U64 top  = 1ULL << (width - 1);
  U64 mask = (width == 64) ? ~0ULL : (top | (top - 1));
  U64 sign = bits & top;
  U64 key  = sign ? (~bits & mask) : (bits | top);
  return key - top;
}

U64 float_bits_of_key(U64 key, I16 width) {
  U64 top  = 1ULL << (width - 1);
  U64 mask = (width == 64) ? ~0ULL : (top | (top - 1));
  U64 k    = (key + top) & mask;
  if (k & top) {
    return k ^ top;
  }
  return ~k & mask;
}

I64 float_key_of_f64(F64 x) {
  return (I64)float_key_of_bits(float_bits_of_f64(x), 64);
}

F64 float_f64_of_key(I64 key) {
  return float_f64_of_bits(float_bits_of_key((U64)key, 64));
}

I64 float_key_of_f32(F32 x) {
  return (I64)(I32)float_key_of_bits(float_bits_of_f32(x), 32);
}

F32 float_f32_of_key(I64 key) {
  return float_f32_of_bits(float_bits_of_key((U64)(I32)key, 32));
}

void float_test(void) {
  { // bijection f32
    U64 x = 0x123456789abcdefULL;
    for (I32 i = 0; i < 100000; i++) {
      x = x * 6364136223846793005ULL + 1442695040888963407ULL;
      U64 bits    = (U32)(x >> 32);
      U64 key     = float_key_of_bits(bits, 32);
      U64 back    = float_bits_of_key(key, 32);
      assert(bits == back);
    }
  }
  { // bijection f64
    U64 x = 0xdeadbeefcafef00dULL;
    for (I32 i = 0; i < 100000; i++) {
      x = x * 6364136223846793005ULL + 1442695040888963407ULL;
      U64 bits = x;
      U64 key  = float_key_of_bits(bits, 64);
      U64 back = float_bits_of_key(key, 64);
      assert(bits == back);
    }
  }
  { // ordering f32
    I64 neg_nan  = float_key_of_f32(float_f32_of_bits(0xffffffff)); // negative NaN, max payload
    I64 neg_inf  = float_key_of_f32(float_f32_of_bits(0xff800000));
    I64 neg_one  = float_key_of_f32(-1.0f);
    I64 neg_zero = float_key_of_f32(-0.0f);
    I64 pos_zero = float_key_of_f32( 0.0f);
    I64 pos_one  = float_key_of_f32( 1.0f);
    I64 pos_inf  = float_key_of_f32(float_f32_of_bits(0x7f800000));
    I64 pos_nan  = float_key_of_f32(float_f32_of_bits(0x7fffffff)); // positive NaN, max payload
    assert(neg_nan < neg_inf);
    assert(neg_inf < neg_one);
    assert(neg_one < neg_zero);
    assert(neg_zero + 1 == pos_zero);
    assert(pos_zero < pos_one);
    assert(pos_one < pos_inf);
    assert(pos_inf < pos_nan);
    assert(neg_nan == I32_MIN);
    assert(pos_nan == I32_MAX);
    assert(float_f32_of_key(neg_zero) == 0.0f && signbit(float_f32_of_key(neg_zero)));
    assert(float_f32_of_key(pos_zero) == 0.0f && !signbit(float_f32_of_key(pos_zero)));
    assert(isnan(float_f32_of_key(pos_nan)) && !signbit(float_f32_of_key(pos_nan)));
  }
  { // ordering f64
    I64 neg_inf = float_key_of_f64(-INFINITY);
    I64 pos_inf = float_key_of_f64( INFINITY);
    I64 neg_one = float_key_of_f64(-1.0);
    I64 pos_one = float_key_of_f64( 1.0);
    assert(neg_inf < neg_one && neg_one < pos_one && pos_one < pos_inf);
    assert(float_f64_of_key(float_key_of_f64(3.14159)) == 3.14159);
    assert(float_f64_of_key(neg_inf) < -1.0e308);
    assert(float_f64_of_key(pos_inf) >  1.0e308);
    assert(isnan(float_f64_of_key(float_key_of_f64(NAN))));
  }
}

Umi power_of_2_up(Umi v) {
  if (v <= 1) {
    return 1;
  }
  v--;
  v |= v >> 1;
  v |= v >> 2;
  v |= v >> 4;
  v |= v >> 8;
  v |= v >> 16;
  v |= v >> 32;
  v++;
  return v;
}

Umi align_up(Umi val, Umi alignment) {
  Umi over_up             = val + alignment - 1;
  Umi first_bits_off_mask = ~(alignment - 1);
  Umi masked              = over_up & first_bits_off_mask;
  return masked;
}

#if __has_feature(address_sanitizer) || defined(__SANITIZE_ADDRESS__)
  #include <sanitizer/asan_interface.h>
  #define ASAN_POISON(addr, size)   __asan_poison_memory_region(addr, size)
  #define ASAN_UNPOISON(addr, size) __asan_unpoison_memory_region(addr, size)
#else
  #define ASAN_POISON(addr, size)   ((void)0)
  #define ASAN_UNPOISON(addr, size) ((void)0)
#endif

typedef struct Arena Arena;
struct Arena {
  C8* base;
  C8* top;
  Umi   capacity;
  Umi   total;
  I8    alignment;
};

Umi arena_alloc_size(Umi capacity) {
#if __has_feature(address_sanitizer) || defined(__SANITIZE_ADDRESS__)
  Umi total  = capacity * 2;
#else
  Umi total  = capacity;
#endif
  Umi size  = sizeof(Arena) + total;
  return size;
}

Arena* arena_init(Umi capacity) {
#if __has_feature(address_sanitizer) || defined(__SANITIZE_ADDRESS__)
  Umi total  = capacity * 2;
#else
  Umi total  = capacity;
#endif
  C8* memory = xmalloc(sizeof(Arena) + total);
  Arena* arena = (Arena*)memory;
         arena->base     = memory + sizeof(Arena);
         arena->top      = arena->base;
         arena->total    = total;
         arena->capacity = capacity;
         arena->alignment = 8;

  ASAN_POISON(arena->base, total);
  return arena;
}

#define arena_push_type(arena, type, length) arena_push((arena), sizeof(type) * (length))
#define arena_push_zero_type(arena, type, length) arena_push_zero((arena), sizeof(type) * (length))
#define memset_zero_type(ptr, type, length) memset((ptr), 0, sizeof(type) * (length))

void profile_arena_push(Umi requested_bytes, Umi arena_bytes);
void profile_arena_release(Umi bytes);
void profile_arena_extend(Smi arena_delta, Umi requested_bytes);
void arena_reserve(Arena* arena, void* base, Umi size) {
  assert(arena->base <= (C8*)base);
  assert((C8*)base <= arena->top);
  assert((C8*)base + size <= arena->base + arena->total);

  Umi offset = size - (arena->top - (C8*)base);
  Umi aligned_size = align_up(offset, arena->alignment);
  Umi redzone_size = aligned_size;
  Umi total        = aligned_size + redzone_size;

  ASAN_UNPOISON(base, size);

  arena->top = (C8*)arena->top + total;
  profile_arena_push(size, total);
}

void* arena_push(Arena* arena, Umi size) {
  Umi aligned_size = align_up(size, arena->alignment);
  Umi redzone_size = aligned_size;
  Umi total        = aligned_size + redzone_size;

  assert(arena->top + total <= arena->base + arena->total);

  void* result   = arena->top;

  ASAN_UNPOISON(result,  size);

  arena->top = (C8*)arena->top + total;
  profile_arena_push(size, total);
  return result;
}

Arena* arena_part(Arena* arena, Umi capacity) {
#if __has_feature(address_sanitizer) || defined(__SANITIZE_ADDRESS__)
  Umi total = capacity * 2;
#else
  Umi total = capacity;
#endif
  Arena* new_arena = arena_push(arena, sizeof(Arena));
         new_arena->base      = arena_push(arena, total);
         new_arena->top       = new_arena->base;
         new_arena->total     = total;
         new_arena->capacity  = capacity;
         new_arena->alignment = 8;

  ASAN_POISON(new_arena->base, total);
  return new_arena;
}

void* arena_push_zero(Arena* arena, Umi size) {
  void* mem = arena_push(arena, size);
  memset(mem, 0, size);
  return mem;
}

void arena_release_all(Arena* arena) {
  ASAN_POISON(arena->base, arena->total);
  profile_arena_release((U64)(arena->top - arena->base));
  arena->top = arena->base;
}

void arena_release_mark(Arena* arena, void* mark) {
  Umi released_size = (C8*)arena->top - (C8*)mark;
  ASAN_POISON(mark, released_size);
  arena->top = mark;
  profile_arena_release(released_size);
}

void arena_extend(Arena* arena, void* ptr, Umi size) {
  C8* base_ptr = ptr;
  // assert(arena->top - ARENA_REDZONE_SIZE < base_ptr + size);
  Umi aligned_size = align_up(size, arena->alignment);
  Umi redzone_size = aligned_size;
  Umi total        = aligned_size + redzone_size;
  assert(base_ptr + total <= arena->base + arena->total);

  void* redzone  = base_ptr + aligned_size;

  ASAN_UNPOISON(ptr,  aligned_size);
  ASAN_POISON  (redzone, redzone_size);

  C8* old_top = arena->top;
  C8* new_top = base_ptr + total;
  Umi old_span = old_top > base_ptr ? (Umi)(old_top - base_ptr) : 0;
  Umi old_aligned_payload = old_span / 2;
  Umi requested = size > old_aligned_payload ? size - old_aligned_payload : 0;

  arena->top = new_top;
  profile_arena_extend((Smi)(new_top - old_top), requested);
}

C8* arena_mark(Arena* arena) {
  return arena->top;
}

void arena_free(Arena* arena) {
  ASAN_UNPOISON(arena->base, arena->total);
  if (arena->base) {
    profile_arena_release((U64)(arena->top - arena->base));
  }
  arena->top = NULL;
  arena->base = NULL;
  free(arena);
}

void arena_test() {
  Arena* arena = arena_init(KB(64));
  C8* buf0 = arena_push(arena, 16);
  assert(arena->base + 16 <= arena->top);
  assert(buf0 + 16 <= arena->top);
  C8* buf1 = arena_push(arena, 32);
  assert(arena->base + 16 + 32 <= arena->top);
  assert(buf0 + 16 <= buf1);
  C8* buf2 = arena_push(arena, 64);
  assert(arena->base + 16 + 32 + 64 <= arena->top);
  assert(buf1 + 32 <= buf2);
  arena_free(arena);
}

U64 hash_bytes(const void* ptr, U64 len) {
  U64 x = 0xcbf29ce484222325;
  C8* buf = (C8 *)ptr;
  for (U64 i = 0; i < len; i++) {
    x ^= buf[i];
    x *= 0x100000001b3;
    x ^= x >> 32;
  }
  return x;
}

U64 hash_u64(U64 x) {
  x *= 0xff51afd7ed558ccd;
  x ^= x >> 32;
  return x;
}

U64 hash_mix(U64 x, U64 y) {
  x ^= y;
  x *= 0xff51afd7ed558ccd;
  x ^= x >> 32;
  return x;
}

// array
#define pool(arena, type, max_length) (type ## _Pool){.base = arena_push_zero_type((arena), type, (max_length)), .length = 0 }
#define empty(array) ((array).length == 0)
#define push(array, item) ((array).base[(array).length++] = (item), (array).base[(array).length-1])
#define add(array, item) do {(array).base[(array).length++] = (item);} while (0)
#define new(array) ((array).base[(array).length++])
#define pop(array) ((array).base[--(array).length])
#define del(array) (--(array).length)
#define top(array) ((array).base[(array).length-1])
#define get(array, index) ((array).base[(index)])
#define put(array, index, value) ((array).base[(index)] = (value))

#define min(x, y) ((x) <= (y) ? (x) : (y))
#define max(x, y) ((x) >= (y) ? (x) : (y))

// flexible array
#define fa_empty(fa) ((fa)->length == 0)
#define fa_push(fa, item) ((fa)->base[(fa)->length++] = (item), ((fa)->length)-1)
#define fa_add(fa, item) do {(fa)->base[(fa)->length++] = (item);} while(0)
#define fa_new(fa) ((fa)->base[(fa)->length++])
#define fa_pop(fa) ((fa)->base[--(fa)->length])
#define fa_del(fa) (--(fa)->length)
#define fa_top(fa) ((fa)->base[(fa)->length-1])
#define fa_get(fa, index) ((fa)->base[(index)])
#define fa_put(fa, index, value) ((fa)->base[(index)] = (value))
#define fa_temp(arena, fa) fa = arena_push_zero((arena), sizeof(*fa))
#define fa_init(arena, fa, len) fa = arena_push((arena), sizeof(*(fa)) + (len) * sizeof((fa)->base[0])); (fa)->length = 0
#define fa_init_zero(arena, fa, len) fa = arena_push_zero((arena), sizeof(*(fa)) + (len) * sizeof((fa)->base[0])); (fa)->length = 0
#define fa_extend(arena, fa, item) do { arena_extend((arena), (fa), sizeof(*(fa)) + ((fa)->length+1)*sizeof(*(fa)->base)); fa_add((fa), (item)); } while (0)
#define fa_perm(arena, fa)

typedef struct Hash_Set Hash_Set;
struct Hash_Set {
  I32  cap;
  I32  len;
  void** list;
  void** keys;
};

Umi hash_set_alloc_size(Umi capacity) {
  Umi cap = 2*power_of_2_up(capacity);
  Umi result = sizeof(void*)*cap + sizeof(void*)*capacity;
  return result;
}

Hash_Set hash_set_init(Arena* arena, Umi capacity) {
  Hash_Set set = {};
  set.cap  = 2*power_of_2_up(capacity);
  set.len  = 0;
  set.keys = arena_push_zero(arena, sizeof(void*)*set.cap);
  set.list = arena_push_zero(arena, sizeof(void*)*capacity);
  return set;
}

Hash_Set hash_set_copy(Arena* arena, Hash_Set set) {
  Hash_Set new_set = {};
  I32 size = sizeof(void*)*set.cap;
  new_set.cap  = set.cap;
  new_set.len  = set.len;
  new_set.keys = arena_push(arena, size);
  new_set.list = arena_push(arena, sizeof(void*) * set.len);
  memcpy(new_set.keys, set.keys, size);
  memcpy(new_set.list, set.list, sizeof(void*) * set.len);

  return new_set;
}

B8 hash_set_put(Hash_Set* set, void* key) {
  I32 i = hash_u64((U64)key);
  for (;;) {
    i &= set->cap - 1;
    if (!set->keys[i]) {
      set->keys[i] = key;
      set->list[set->len++] = key;
      return true;
    }
    else if (set->keys[i] == key) {
      return false;
    }
    i++;
  }
}

B8 hash_set_exists(Hash_Set* set, void* key) {
  I32 i = hash_u64((U64)key);
  for (;;) {
    i &= set->cap - 1;
    if (!set->keys[i]) {
      return false;
    }
    else if (set->keys[i] == key) {
      return true;
    }
    i++;
  }
}

Hash_Set hash_set_meet(Arena* arena, Hash_Set* one, Hash_Set* two) {
  if (one->len > two->len) {
    return hash_set_meet(arena, two, one);
  }
  Hash_Set new_set = hash_set_init(arena, one->len);
  for (I32 i = 0; i < one->len; i++) {
    void* key = one->list[i];
    if (hash_set_exists(two, key)) {
      hash_set_put(&new_set, key);
    }
  }
  return new_set;
}

Hash_Set hash_set_join(Arena* arena, Hash_Set* one, Hash_Set* two) {
  Hash_Set new_set = hash_set_init(arena, one->len + two->len);
  for (I32 i = 0; i < one->len; i++) {
    hash_set_put(&new_set, one->list[i]);
  }
  for (I32 i = 0; i < two->len; i++) {
    hash_set_put(&new_set, two->list[i]);
  }
  return new_set;
}

Hash_Set hash_set_exclude(Arena* arena, Hash_Set* set, void* key) {
  Hash_Set new_set = hash_set_init(arena, set->len);
  for (I32 i = 0; i < set->len; i++) {
    if (set->list[i] != key) {
      hash_set_put(&new_set, set->list[i]);
    }
  }
  return new_set;
}

Hash_Set hash_set_include(Arena* arena, Hash_Set* set, void* key) {
  Hash_Set new_set = hash_set_init(arena, set->len + 1);
  for (I32 i = 0; i < set->len; i++) {
    hash_set_put(&new_set, set->list[i]);
  }
  hash_set_put(&new_set, key);
  return new_set;
}

B8 hash_set_is_equal(Hash_Set one, Hash_Set two) {
  if (one.len != two.len) return false;
  for (I32 i = 0; i < one.len; i++) {
    void* key = one.list[i];
    B8 exists = hash_set_exists(&two, key);
    if (!exists) {
      return false;
    }
  }
  return true;
}

typedef struct Hash_Map Hash_Map;
struct Hash_Map {
  I32  cap;
  I32  len;
  void** list;
  void** keys;
  void** vals;
};

Umi hash_map_alloc_size(Umi capacity) {
  Umi cap = 2*power_of_2_up(capacity);
  Umi result = sizeof(void*)*cap + sizeof(void*)*cap + sizeof(void*)*capacity;
  return result;
}

Hash_Map hash_map_init(Arena* arena, Umi capacity) {
  Hash_Map map = {};
  map.cap  = 2*power_of_2_up(capacity);
  map.len  = 0;
  map.keys = arena_push_zero(arena, sizeof(void*)*map.cap);
  map.list = arena_push_zero(arena, sizeof(void*)*capacity);
  map.vals = arena_push(arena, sizeof(void*)*map.cap);
  return map;
}

Hash_Map* hash_map_new(Arena* arena, Umi capacity) {
  Hash_Map* map = arena_push_type(arena, Hash_Map, 1);
  *map = hash_map_init(arena, capacity);
  return map;
}

Hash_Map hash_map_copy(Arena* arena, Hash_Map map) {
  Hash_Map new_map = {};
  I32 size = sizeof(void*)*new_map.cap;
  new_map.cap  = map.cap;
  new_map.len  = map.len;
  new_map.keys = arena_push(arena, size);
  new_map.list = arena_push(arena, map.len);
  new_map.vals = arena_push(arena, size);

  memcpy(new_map.keys, map.keys, size);
  memcpy(new_map.vals, map.vals, size);
  memcpy(new_map.list, map.list, map.len);

  return new_map;
}

B8 hash_map_change_if_exists(Hash_Map* map, void* key, void* val) {
  I32 i = hash_u64((U64)key);
  for (;;) {
    i &= map->cap - 1;
    if (!map->keys[i]) {
      return false;
    }
    else if (map->keys[i] == key) {
      map->vals[i] = val;
      return true;
    }
    i++;
  }
}

void hash_map_put(Hash_Map* map, void* key, void* val) {
  I32 i = hash_u64((U64)key);
  for (;;) {
    i &= map->cap - 1;
    if (!map->keys[i]) {
      map->keys[i] = key;
      map->vals[i] = val;
      map->list[map->len++] = key;
      break;
    }
    else if (map->keys[i] == key) {
      map->vals[i] = val;
      break;
    }
    i++;
  }
}

void* hash_map_get(Hash_Map map, void* key) {
  I32 i = hash_u64((U64)key);
  for (;;) {
    i &= map.cap - 1;
    if (!map.keys[i]) {
      return 0;
    }
    else if (map.keys[i] == key) {
      return map.vals[i];
    }
    i++;
  }
}

void hash_map_put_i32(Hash_Map* map, void* key, I32 val) {
  I64 cast = val+1;
  hash_map_put(map, key, (void*)cast);
}

I32 hash_map_get_i32(Hash_Map map, void* key) {
  void* val = hash_map_get(map, key);
  I64 i64 = (I64)val - 1;
  return i64;
}

void* hash_map_i32_get(Hash_Map map, I32 key) {
  I64 cast = key+1;
  void* val = hash_map_get(map, (void*)cast);
  return val;
}

void hash_map_i32_put(Hash_Map* map, I32 key, void* val) {
  I64 cast = key+1;
  hash_map_put(map, (void*)cast, val);
}

I32 hash_map_i32_get_i32(Hash_Map map, I32 key) {
  I64 cast = key+1;
  I32 val  = hash_map_get_i32(map, (void*)cast);
  return val;
}

void hash_map_i32_put_i32(Hash_Map* map, I32 key, I32 val) {
  I64 cast = key+1;
  hash_map_put_i32(map, (void*)cast, val);
}

B8 hash_map_is_equal(Hash_Map one, Hash_Map two) {
  if (one.len != two.len) return false;
  for (I32 i = 0; i < one.len; i++) {
    void* key = one.list[i];
    void* one_val = hash_map_get(one, key);
    void* two_val = hash_map_get(two, key);
    if (one_val != two_val) {
      return false;
    }
  }
  return true;
}

Umi file_size(Cstr path) {
  I32 fd = open(path, O_RDONLY);
  if (fd < 0) return 0;
  struct stat st;
  if (fstat(fd, &st) < 0) {
    close(fd);
    return 0;
  }
  Umi size = st.st_size;
  close(fd);
  return size;
}

Str_View file_read(Cstr path) {
  I32 fd = open(path, O_RDONLY);
  if (fd < 0) return (Str_View){0, 0};

  struct stat st;
  if (fstat(fd, &st) < 0) {
    close(fd);
    return (Str_View){0, 0};;
  }
  Umi size = st.st_size;

  Str_View result = { .base = "", .length = size };
  if (size > 0) {
    U64 pagesz = sysconf(_SC_PAGESIZE);
    Umi map_len = ((size + 1 + pagesz - 1) / pagesz) * pagesz;

    result.base = mmap(NULL, size,
              PROT_READ,
              MAP_PRIVATE,
              fd, 0);
    close(fd);
    if (result.base == MAP_FAILED) return (Str_View){0, 0};

    if (mprotect((void*)result.base, map_len, PROT_READ) != 0) {
      perror("mprotect");
    }
  }
  return result;
}

B8 file_write(Cstr path, Str_View data) {
  I32 fd = open(path, O_RDWR | O_CREAT | O_TRUNC, 0644);
  if (fd < 0) return false;

  if (ftruncate(fd, (Off)data.length) < 0) { close(fd); return false; }

  if (data.length == 0) return close(fd) == 0;

  void* p = mmap(NULL, data.length, PROT_WRITE | PROT_READ, MAP_SHARED, fd, 0);
  if (p == MAP_FAILED) { close(fd); return false; }

  memcpy(p, data.base, data.length);

  B8 ok = (msync(p, data.length, MS_SYNC) == 0);
  munmap(p, data.length);
  close(fd);
  return ok;
}
