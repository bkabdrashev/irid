typedef enum Ir_Flag {
  Ir_Flag_unary  = Ast_Flag_unary,
  Ir_Flag_binary = Ast_Flag_binary,
} Ir_Flag;

typedef enum Ir_Kind {
  Ir_Kind_none = 0,

  Ir_Kind_int = Ast_Kind_int,
  Ir_Kind_float = Ast_Kind_float,
  Ir_Kind_str = Ast_Kind_str,

  Ir_Kind_add = Ast_Kind_add | Ir_Flag_binary,
  Ir_Kind_sub = Ast_Kind_sub | Ir_Flag_binary,
  Ir_Kind_mul = Ast_Kind_mul | Ir_Flag_binary,
  Ir_Kind_div = Ast_Kind_div | Ir_Flag_binary,
  Ir_Kind_rem = Ast_Kind_rem | Ir_Flag_binary,

  Ir_Kind_or  = Ast_Kind_or  | Ir_Flag_binary,
  Ir_Kind_xor = Ast_Kind_xor | Ir_Flag_binary,
  Ir_Kind_and = Ast_Kind_and | Ir_Flag_binary,

  Ir_Kind_logic_and = Ast_Kind_logic_and | Ir_Flag_binary,
  Ir_Kind_logic_or  = Ast_Kind_logic_or  | Ir_Flag_binary,

  Ir_Kind_eq  = Ast_Kind_eq | Ir_Flag_binary,
  Ir_Kind_ne  = Ast_Kind_ne | Ir_Flag_binary,
  Ir_Kind_lt  = Ast_Kind_lt | Ir_Flag_binary,
  Ir_Kind_le  = Ast_Kind_le | Ir_Flag_binary,
  Ir_Kind_gt  = Ast_Kind_gt | Ir_Flag_binary,
  Ir_Kind_ge  = Ast_Kind_ge | Ir_Flag_binary,
  Ir_Kind_call = Ast_Kind_call | Ir_Flag_binary,

  Ir_Kind_array      = Ast_Kind_array     | Ir_Flag_binary,
  Ir_Kind_ptr_offset = Ast_Kind_subscript | Ir_Flag_binary,
  Ir_Kind_span       = Ast_Kind_span      | Ir_Flag_unary,

  Ir_Kind_join  = Ast_Kind_join  | Ir_Flag_binary,
  Ir_Kind_meet  = Ast_Kind_meet  | Ir_Flag_binary,
  Ir_Kind_range = Ast_Kind_range | Ir_Flag_binary,

  Ir_Kind_neg = Ast_Kind_neg | Ir_Flag_unary,
  Ir_Kind_pos = Ast_Kind_pos | Ir_Flag_unary,

  Ir_Kind_run       = Ast_Kind_run | Ir_Flag_unary,
  Ir_Kind_load      = Ast_Kind_load | Ir_Flag_unary,
  Ir_Kind_var       = Ast_Kind_name,
  Ir_Kind_ptr       = Ast_Kind_ptr | Ir_Flag_unary,
  Ir_Kind_store     = Ast_Kind_assign | Ir_Flag_binary,

  Ir_Kind_import = Ast_Kind_import,

  Ir_Kind_record          = 130,
  Ir_Kind_group           = 131,
  Ir_Kind_position_offset = 132,
  Ir_Kind_name_offset     = 134,
  Ir_Kind_maybe_using     = 135,

  Ir_Kind_fun  = 136,
  Ir_Kind_arg  = 137,
  Ir_Kind_macro_par   = 139,
  Ir_Kind_typeof_load = 140 | Ir_Flag_unary,

  Ir_Kind_int_cast             = 141,
  Ir_Kind_record_cast          = 142,
  Ir_Kind_array_cast           = 143,
  Ir_Kind_span_from_array_cast = 144,
  Ir_Kind_float_cast           = 145,
  Ir_Kind_float_from_int_cast  = 146,
  Ir_Kind_int_from_float_cast  = 147,

  Ir_Kind_foreign = 150,
  Ir_Kind_bits    = 151,
  Ir_Kind_len     = 152,
  Ir_Kind_type    = 153,
  Ir_Kind_ieee    = 154,
  Ir_Kind_use     = 155 | Ir_Flag_unary,
} Ir_Kind;

typedef struct Ir    Ir;
typedef struct Block Block;
typedef struct Fun   Fun;
typedef struct Type  Type;
typedef struct Var   Var;

typedef struct Ir_Pair Ir_Pair;
struct Ir_Pair { Ir* one; Ir* two; };

typedef struct Use Use;
struct Use {
  Use* next;
  Ir*  base;
  I32  depth;
  Loc  loc;
};

typedef struct Maybe_Using Maybe_Using;
struct Maybe_Using {
  Str* name;
  Use* uses;
};

typedef struct Name_Offset Name_Offset;
struct Name_Offset { Ir* of; Str* at; };

typedef struct Declare Declare;
struct Declare { Var* var; };

typedef struct Position_Offset Position_Offset;
struct Position_Offset { Ir* of; I32 at; };

typedef struct Int_Extend Int_Extend;
struct Int_Extend { Ir* value; I16 bits; };

typedef struct Rec Rec;
struct Rec {
  I32      length;
  Ir**     irs;
  Str**    names;
  Hash_Map position_from_name;
};

typedef struct Type Type;
typedef struct Var Var;
typedef struct Blocks Blocks;

typedef struct Relation Relation;
struct Relation {
  Type* lhs;
  Type* rhs;
};

typedef struct Cell Cell;
typedef struct Relations Relations;
struct Relations {
  Cell*     cell;
  I32       length;
  Relation* base;
};

typedef struct Cells Cells;
struct Cell {
  I32    offset;
  B8     global;
  Type** block_types;
  Fun*   current_fun;
  Relations relations;
  Cells* cells;
};

struct Cells {
  I32   length;
  Cell  base[];
};

typedef enum Var_State {
  Var_State_unresolved,
  Var_State_resolving,
  Var_State_resolved,
} Var_State;

typedef enum Var_Kind {
  Var_Kind_none,
  Var_Kind_pointee,
  Var_Kind_constant,
  Var_Kind_assigned,
  Var_Kind_declared,
  Var_Kind_temporary,
} Var_Kind;

struct Var {
  Var_Kind  kind;
  Var_State state;
  I32   index;
  Str*  name;
  Loc   loc;
  Ir*     declared_ir;
  Blocks* blocks;
  Type*   declared;
  Cell*   cell;
};

struct Ir {
  Ir_Kind kind;
  union {
    I64     i64;
    F64     f64;
    Str*    str;
    Var*    var;
    Fun*    fun;
    Rec*    rec;
    Ir_Pair binary;
    Ir*     unary;
    Type*   type;
    Source* source;
    Position_Offset position;
    Name_Offset     name_offset;
    Maybe_Using     maybe_using;
    Declare         declare;
    Int_Extend      int_cast;
    Ir*             cast_value;
  };
  Loc loc;
};

typedef struct Ir_Pool Ir_Pool;
struct Ir_Pool {
  I32 length;
  Ir* base;
};

typedef struct Irs Irs;
struct Irs {
  I32 length;
  Ir* base[];
};

typedef struct Ir_Field Ir_Field;
struct Ir_Field {
  Str* name;
  I32  pos;
  Ir*  ir;
};

typedef struct Jump Jump;
struct Jump {
  Block* to_block;
};

typedef struct Branch Branch;
struct Branch {
  Ir*  cond;
  Jump eqz;
  Jump nez;
};

typedef struct Fun_Pool Fun_Pool;
struct Fun_Pool {
  Fun* base;
  I32  length;
};

typedef struct Block_Pool Block_Pool;
struct Block_Pool {
  I32    length;
  Block* base;
};

typedef struct Var_Pool Var_Pool;
struct Var_Pool {
  I32  length;
  Var* base;
};

typedef enum Block_Kind {
  Block_Kind_none,
  Block_Kind_jump,
  Block_Kind_branch,
} Block_Kind;

typedef enum Block_State {
  Block_State_unknown,
  Block_State_unreachable,
  Block_State_reachable,
} Block_State;

struct Blocks {
  I32    length;
  Block* base[];
};

typedef struct Vars Vars;
struct Vars {
  I32  length;
  Var* base[];
};

typedef struct Block_List Block_List;
struct Block_List {
  I32    length;
  Block** base;
};

struct Block {
  Block_Kind kind;
  Block_State state;
  I32 id;
  B8 is_present_in_worklist;
  B8 is_loop_head;

  B8 is_scc_visited;
  B8 is_on_scc_stack;
  I32 sccid;
  I32 low_sccid;

  B8 is_dfs_visited;
  I32 rpo;
  Block* idom;

  Block_List preds;

  Irs* irs;
  Irs* sem_irs;
  // Hash_Map out_var_types;
  // Hash_Map assigned;
  union {
    Jump   jump;
    Branch branch;
  };
};

typedef struct Rec_Pool Rec_Pool;
struct Rec_Pool {
  I32  length;
  Rec* base;
};

typedef struct Hash_Map_Pool Hash_Map_Pool;
struct Hash_Map_Pool {
  Hash_Map* base;
  I32       length;
};

typedef Hash_Map* Hash_Map_Ref;
typedef struct Hash_Map_Ref_Pool Hash_Map_Ref_Pool;
struct Hash_Map_Ref_Pool {
  Hash_Map_Ref* base;
  I32           length;
};

typedef enum Fun_Kind {
  Fun_Kind_none  = 0,
  Fun_Kind_macro = 1,
  Fun_Kind_type  = 2,
  Fun_Kind_temp  = 3,
} Fun_Kind;

struct Fun {
  Fun_Kind kind;
  B8      global;
  Str*    name;
  Blocks* blocks;
  Block*  ret_block;
  Vars*   vars;
  Ir*     arg_var;
  Ir*     ret_ir;
  Type*   type;
  Blocks* worklist;
};

typedef struct Fun* Fun_Ref;
typedef struct Fun_Ref_Pool Fun_Ref_Pool;
struct Fun_Ref_Pool {
  Fun_Ref* base;
  I32      length;
};

typedef enum Sym_Kind {
  Sym_Kind_none      = 0,
  Sym_Kind_constant  = 1,
  Sym_Kind_variable  = 2,
  Sym_Kind_parameter = 3,
  Sym_Kind_field     = 4,
} Sym_Kind;

typedef struct Sym Sym;
struct Sym {
  Sym_Kind  kind;
  Ast* ast;
  Ir*  ir;
  Loc  loc;
};

typedef struct Sym_Pool Sym_Pool;
struct Sym_Pool {
  I32  length;
  Sym* base;
};

typedef struct Irgen Irgen;
struct Irgen {
  Arena*  perm_arena;
  Arena*  temp_block_arena;
  Arena*  temp_var_arena;
  Arena*  temp_ir_arena;

  Fun_Pool    funs;
  Fun_Pool    funs_temp;
  Sym_Pool    syms;
  Var_Pool    vars;
  Block_Pool  blocks;
  Rec_Pool    records;
  Ir_Pool     irs;

  Str*        str_begin;
  Str*        str_nil;
  Str*        str_anon;
  Str*        str_iter;
  Str*        str_len;
  Str*        str_bits;
  Str*        str_type;
  Str*        str_foreign;
  Str*        str_float;
  Str*        str_main;
  Str*        str_end;
  I32         str_count;

  Ir*         irid_none;
  Hash_Map    builtins;
  Ir*         irid_begin;
  Ir*         irid_len;
  Ir*         irid_bits;
  Ir*         irid_type;
  Ir*         irid_foreign;
  Ir*         irid_float;
  Ir*         irid_end;
  I32         irid_count;

  Fun_Ref_Pool      fun_stack;
  Blocks*           unresolved_breaks;
  Hash_Map_Ref_Pool scope_stack;
  Use*        uses;
  I32         block_length_max;

  Diags*      diags;
  jmp_buf     fatal;
  B8          fatal_ready;
  Loc         ast_loc;
};
typedef struct Range Range;
struct Range {
  I64 lo;
  I64 hi;
};

typedef enum Scalar_Kind {
  Scalar_Kind_int,
  Scalar_Kind_float,
} Scalar_Kind;

typedef struct Scalar Scalar;
struct Scalar {
  Scalar_Kind kind;
  I16         bits_exp;
  I16         bits_man;
  I32         length;
  Range       pairs[];
};

typedef struct Scalar_Pair Scalar_Pair;
struct Scalar_Pair { Scalar* one; Scalar* two; };

typedef struct Pointer Pointer;
struct Pointer {
  Type* declared;
  Hash_Set set;
};

typedef struct Pointer_Pair Pointer_Pair;
struct Pointer_Pair { Pointer* one; Pointer* two; };

typedef struct Function Function;
struct Function {
  Fun* fun;
  Str* foreign_name;
  I32  foreign_id; // TODO: it is better not to create foreign_id; instead rely on foreign_name since it should be unique per declared
  Type* arg;
  Type* ret;
};

typedef struct Functions Functions;
struct Functions {
  I32       length;
  Function* base[];
};

typedef struct Field Field;
struct Field {
  I32   offset;
  I32   pos;
  Cell* cell;
  Str*  name;
  Type* type;
};

typedef struct Record Record;
struct Record {
  I32      length;
  Str**    names;
  Type**   types;
  // NOTE: computed below
  I32*     offsets;
  Hash_Map position_from_name;
};

typedef struct Join Join;
struct Join {
  Hash_Set  records;
};

typedef struct Types Types;
struct Types {
  I32    length;
  Type*  base[];
};

typedef struct Array Array;
struct Array {
  I32    length;
  Type*  of_type;
  Type*  types[];
};

typedef struct Span Span;
struct Span {
  Type*  length;
  Type*  of_type;
};

typedef enum Type_Kind {
  Type_Kind_none,
  Type_Kind_undefined,
  Type_Kind_type,
  Type_Kind_scalar,
  Type_Kind_ptr,
  Type_Kind_array,
  Type_Kind_span,
  Type_Kind_record,
  Type_Kind_fun,
  Type_Kind_join_records,
} Type_Kind;

typedef enum Type_Flag {
  Type_Flag_size_defined   = 1 << 0,
  Type_Flag_comptime_const = 1 << 1,
} Type_Flag;

struct Type {
  Type_Kind kind;
  Type_Flag flag;
  I16 bits_align;
  I16 bits_size;
  union {
    U64       value;
    Type*     type;
    Pointer*  pointer;
    Array*    array;
    Span*     span;
    Scalar*   scalar;
    Record*   record;
    Function* function;
    Str*      str;
    Join*     join;
  };
};

typedef struct Type_Pair Type_Pair;
struct Type_Pair { Type* one; Type* two; };

typedef struct Type_Pool Type_Pool;
struct Type_Pool {
  Type* base;
  I32   length;
};

typedef struct Sem_Narrowed Sem_Narrowed;
struct Sem_Narrowed {
  Cell*         cell;
  Type*         type;
  Sem_Narrowed* next;
};
typedef struct Sem_Tasks Sem_Tasks;
struct Sem_Tasks {
  Block*        block;
  Type*         type;
  Cell*         cell;
  Sem_Narrowed* narrowed;
};

typedef struct Sem Sem;
struct Sem {
  Arena* temp_arena;
  Arena* perm_arena;
  Functions* foreign_funs;
  Type**     type_of_irs;
  Type_Pool  types;

  Hash_Set  type_set;
  Hash_Set  type_type_set;
  Hash_Set  record_set;
  Hash_Set  pointer_set;
  Hash_Set  scalar_set;
  Hash_Set  array_set;
  Hash_Set  span_set;
  Hash_Set  function_set;
  Hash_Set  join_set;

  Type* type_none;
  Type* type_undef;
  Type* type_empty_record;
  Type* type_zero;
  Type* type_one;
  Type* type_zero_one;
  Type* type_len;
  Type* fun_len;
  Type* fun_bits;
  Type* fun_float;
  Type* fun_type_type;
  Type* rec_foreign;
  Type* fun_foreign_c;
  Type* bytes_range;

  Type** elements;

  Str*  str_ptr;
  Str*  str_c;
  struct {
    Type* len;
  } builtin;

  I32 sccid;
  Blocks* scc_stack;
  Fun* current_fun;

  Diags* diags;
  jmp_buf fatal;
  B8 fatal_ready;
  Ir* current_ir;
  Loc current_loc;
  Block* current_block;
};

Sem   sem   = {};
Irgen irgen = {};

Diag* irgen_diag_impl(Diag_Code code, Loc loc, Cstr compiler_file, I32 compiler_line) {
  return diag_error_impl(irgen.diags, code, loc, compiler_file, compiler_line);
}

void irgen_fail(void) {
  if (irgen.fatal_ready) {
    longjmp(irgen.fatal, 1);
  }
  assert(0);
}

void irgen_error_name_impl(Diag_Code code, Loc loc, Str* name,
                           Cstr compiler_file, I32 compiler_line) {
  Diag* diag = irgen_diag_impl(code, loc, compiler_file, compiler_line);
  if (diag) diag->data.name = name;
  irgen_fail();
}

void irgen_error_text_impl(Diag_Code code, Loc loc, Cstr text,
                           Cstr compiler_file, I32 compiler_line) {
  Diag* diag = irgen_diag_impl(code, loc, compiler_file, compiler_line);
  if (diag) diag->data.text = text;
  irgen_fail();
}

void irgen_error_simple_impl(Diag_Code code, Loc loc,
                             Cstr compiler_file, I32 compiler_line) {
  irgen_diag_impl(code, loc, compiler_file, compiler_line);
  irgen_fail();
}

#define irgen_diag(code, loc) \
  irgen_diag_impl((code), (loc), __FILE__, __LINE__)
#define irgen_error_name(code, loc, name) \
  irgen_error_name_impl((code), (loc), (name), __FILE__, __LINE__)
#define irgen_error_text(code, loc, text) \
  irgen_error_text_impl((code), (loc), (text), __FILE__, __LINE__)
#define irgen_error_simple(code, loc) \
  irgen_error_simple_impl((code), (loc), __FILE__, __LINE__)

Ir_Field irgen_record_get_by_position(Rec* record, I32 position) {
  Ir_Field field = {};
  field.name     = record->names[position];
  field.pos = position;
  field.ir = record->irs[position];
  return field;
}

Ir_Field irgen_record_get_by_name(Rec* record, Str* name) {
  I32 position = hash_map_get_i32(record->position_from_name, name);
  Ir_Field field = irgen_record_get_by_position(record, position);
  return field;
}

void string_builder_push_var(String_Builder* sb, Var* var);
void string_builder_push_irid(String_Builder* sb, Ir* ir) {
  if (ir->kind == Ir_Kind_var) {
    string_builder_push_cstr(sb, "@");
    string_builder_push_var(sb, ir->var);
  }
  else if (ir->kind == Ir_Kind_load && ir->unary->kind == Ir_Kind_var) {
    string_builder_push_var(sb, ir->unary->var);
  }
  else if (ir->kind == Ir_Kind_typeof_load && ir->unary->kind == Ir_Kind_var) {
    string_builder_push_var(sb, ir->unary->var);
  }
  else if (ir == irgen.irid_len) {
    string_builder_push_cstr(sb, "len");
  }
  else if (ir == irgen.irid_none) {
    string_builder_push_cstr(sb, "none");
  }
  else if (ir == irgen.irid_bits) {
    string_builder_push_cstr(sb, "bits");
  }
  else if (ir == irgen.irid_type) {
    string_builder_push_cstr(sb, "type");
  }
  else if (ir == irgen.irid_foreign) {
    string_builder_push_cstr(sb, "foreign");
  }
  else if (ir == irgen.irid_float) {
    string_builder_push_cstr(sb, "float");
  }
  else {
    string_builder_push_cstr(sb, "r");
    I32 irid = ir - irgen.irs.base;
    string_builder_push_i64(sb, irid);
  }
}

void string_builder_push_var(String_Builder* sb, Var* var) {
  if (var->name) {
    string_builder_push_str(sb, var->name);
  }
  else {
    string_builder_push_i64(sb, var->index);
  }
}

void string_builder_push_fun(String_Builder* sb, Fun* fun) {
  string_builder_push_cstr(sb, "@");
  if (fun->name != irgen.str_nil) {
    string_builder_push_str(sb, fun->name);
  }
  else {
    I32 fun_offset = fun - irgen.funs.base;
    string_builder_push_i64(sb, fun_offset);
  }
}

void string_builder_push_blockid(String_Builder* sb, Block* block) {
  string_builder_push_cstr(sb, "b");
  I32 blockid = block - irgen.blocks.base;
  string_builder_push_i64(sb, blockid);
}

void string_builder_push_block(String_Builder* sb, Block* block, I32 indent);
void string_builder_push_ir(String_Builder* sb, Ir* ir) {
  string_builder_push_irid(sb, ir);
  string_builder_push_cstr(sb, " = ");
  switch (ir->kind) {
  case Ir_Kind_none:
    string_builder_push_cstr(sb, "none");
  break;
  case Ir_Kind_len:
    string_builder_push_cstr(sb, "len");
  break;
  case Ir_Kind_import:
    string_builder_push_cstr(sb, "import ");
    string_builder_push_str(sb, ir->source->path);
  break;
  case Ir_Kind_foreign:
    string_builder_push_cstr(sb, "foreign");
  break;
  case Ir_Kind_bits:
    string_builder_push_cstr(sb, "bits");
  break;
  case Ir_Kind_ieee:
    string_builder_push_cstr(sb, "float");
  break;
  case Ir_Kind_int:
    string_builder_push_cstr(sb, "int ");
    string_builder_push_i64(sb, ir->i64);
  break;
  case Ir_Kind_float:
    string_builder_push_cstr(sb, "float ");
    string_builder_push_f64(sb, ir->f64);
  break;
  case Ir_Kind_str:
    string_builder_push_cstr(sb, "str ");
    string_builder_push_str(sb, ir->str);
  break;
  case Ir_Kind_maybe_using:
    string_builder_push_cstr(sb, "maybe using ");
    string_builder_push_str(sb, ir->maybe_using.name);
  break;
  case Ir_Kind_var:
    string_builder_push_cstr(sb, "var ");
    string_builder_push_var(sb, ir->var);
    string_builder_push_cstr(sb, ": ");
    if (ir->var->declared_ir) {
      string_builder_push_irid(sb, ir->var->declared_ir);
      if (ir->var->blocks) {
        for (I32 i = 0; i < ir->var->blocks->length; i++) {
          string_builder_push_block(sb, ir->var->blocks->base[i], 3);
        }
      }
    }
  break;
  case Ir_Kind_arg:
    string_builder_push_cstr(sb, "arg");
  break;
  case Ir_Kind_macro_par:
    string_builder_push_cstr(sb, "macro par");
  break;
  case Ir_Kind_fun:
    string_builder_push_cstr(sb, "fun ");
    string_builder_push_fun(sb, ir->fun);
  break;
  case Ir_Kind_position_offset:
    string_builder_push_cstr(sb, "position offset ");
    string_builder_push_irid(sb, ir->position.of);
    string_builder_push_cstr(sb, ".");
    string_builder_push_i64(sb, ir->position.at);
  break;
  case Ir_Kind_name_offset:
    string_builder_push_cstr(sb, "name offset ");
    string_builder_push_irid(sb, ir->name_offset.of);
    string_builder_push_cstr(sb, ".");
    string_builder_push_str(sb, ir->name_offset.at);
  break;
  case Ir_Kind_int_cast:
    string_builder_push_cstr(sb, "int cast ");
    string_builder_push_irid(sb, ir->int_cast.value);
    string_builder_push_cstr(sb, " to ");
    string_builder_push_i64(sb, ir->int_cast.bits);
  break;
  case Ir_Kind_float_cast:
    string_builder_push_cstr(sb, "float cast ");
    string_builder_push_irid(sb, ir->int_cast.value);
    string_builder_push_cstr(sb, " to ");
    string_builder_push_i64(sb, ir->int_cast.bits);
  break;
  case Ir_Kind_float_from_int_cast:
    string_builder_push_cstr(sb, "float from int cast ");
    string_builder_push_irid(sb, ir->cast_value);
  break;
  case Ir_Kind_int_from_float_cast:
    string_builder_push_cstr(sb, "int from float cast ");
    string_builder_push_irid(sb, ir->cast_value);
  break;
  case Ir_Kind_record_cast:
    string_builder_push_cstr(sb, "record cast ");
    string_builder_push_irid(sb, ir->cast_value);
  break;
  case Ir_Kind_array_cast:
    string_builder_push_cstr(sb, "array cast ");
    string_builder_push_irid(sb, ir->cast_value);
  break;
  case Ir_Kind_span_from_array_cast:
    string_builder_push_cstr(sb, "span_from_array cast ");
    string_builder_push_irid(sb, ir->cast_value);
  break;
  case Ir_Kind_group:
    string_builder_push_cstr(sb, "group ");
    for (I32 i = 0; i < ir->rec->length; i++) {
      Ir_Field field = irgen_record_get_by_position(ir->rec, i);
      if (field.name) {
        string_builder_push_cstr(sb, " ");
        string_builder_push_str(sb, field.name);
        if (field.ir) {
          string_builder_push_cstr(sb, ":");
          string_builder_push_irid(sb, field.ir);
        }
      }
      else {
        string_builder_push_cstr(sb, " ");
        string_builder_push_irid(sb, field.ir);
      }
    }
  break;
  case Ir_Kind_record:
    string_builder_push_cstr(sb, "record");
    for (I32 i = 0; i < ir->rec->length; i++) {
      Ir_Field field = irgen_record_get_by_position(ir->rec, i);
      if (field.name) {
        string_builder_push_cstr(sb, " ");
        string_builder_push_str(sb, field.name);
        if (field.ir) {
          string_builder_push_cstr(sb, ":");
          string_builder_push_irid(sb, field.ir);
        }
      }
      else {
        string_builder_push_cstr(sb, " ");
        string_builder_push_irid(sb, field.ir);
      }
    }
  break;
  case Ir_Kind_meet:  string_builder_push_cstr(sb, "and list");
    for (I32 i = 0; i < ir->rec->length; i++) {
      Ir_Field field = irgen_record_get_by_position(ir->rec, i);
      assert(!field.name);
      string_builder_push_cstr(sb, " ");
      string_builder_push_irid(sb, field.ir);
    }
  break;
  case Ir_Kind_add:  string_builder_push_cstr(sb, "add "); break;
  case Ir_Kind_sub:  string_builder_push_cstr(sb, "sub "); break;
  case Ir_Kind_mul:  string_builder_push_cstr(sb, "mul "); break;
  case Ir_Kind_div:  string_builder_push_cstr(sb, "div "); break;
  case Ir_Kind_rem:  string_builder_push_cstr(sb, "mod "); break;

  case Ir_Kind_or:   string_builder_push_cstr(sb, "or "); break;
  case Ir_Kind_xor:  string_builder_push_cstr(sb, "xor "); break;
  case Ir_Kind_and:  string_builder_push_cstr(sb, "and "); break;

  case Ir_Kind_logic_and: string_builder_push_cstr(sb, "logic and "); break;
  case Ir_Kind_logic_or:  string_builder_push_cstr(sb, "logic or "); break;

  case Ir_Kind_join: string_builder_push_cstr(sb, "join "); break;
  case Ir_Kind_neg: string_builder_push_cstr(sb, "neg "); break;
  case Ir_Kind_pos: string_builder_push_cstr(sb, "pos "); break;
  case Ir_Kind_load: string_builder_push_cstr(sb, "load "); break;
  case Ir_Kind_typeof_load: string_builder_push_cstr(sb, "typeof load "); break;
  case Ir_Kind_ptr:  string_builder_push_cstr(sb, "ptr "); break;
  case Ir_Kind_store: string_builder_push_cstr(sb, "store "); break;
  case Ir_Kind_eq: string_builder_push_cstr(sb, "eq "); break;
  case Ir_Kind_ne: string_builder_push_cstr(sb, "ne "); break;
  case Ir_Kind_lt: string_builder_push_cstr(sb, "lt "); break;
  case Ir_Kind_le: string_builder_push_cstr(sb, "le "); break;
  case Ir_Kind_gt: string_builder_push_cstr(sb, "gt "); break;
  case Ir_Kind_ge: string_builder_push_cstr(sb, "ge "); break;
  case Ir_Kind_call: string_builder_push_cstr(sb, "call "); break;
  case Ir_Kind_range: string_builder_push_cstr(sb, "range "); break;
  case Ir_Kind_array: string_builder_push_cstr(sb, "array "); break;
  case Ir_Kind_span:  string_builder_push_cstr(sb, "span "); break;
  case Ir_Kind_type:  string_builder_push_cstr(sb, "type "); break;
  case Ir_Kind_run:   string_builder_push_cstr(sb, "run "); break;
  case Ir_Kind_use:   string_builder_push_cstr(sb, "use "); break;
  case Ir_Kind_ptr_offset: string_builder_push_cstr(sb, "ptr offset "); break;
  default: {
    assert(0);
  } break;
  }
  if (ir->kind & Ir_Flag_binary) {
    string_builder_push_irid(sb, ir->binary.one);
    string_builder_push_cstr(sb, " ");
    string_builder_push_irid(sb, ir->binary.two);
  }
  else if (ir->kind & Ir_Flag_unary) {
    string_builder_push_irid(sb, ir->unary);
  }
}

void string_builder_push_block(String_Builder* sb, Block* block, I32 indent) {
  string_builder_push_cstr(sb, "\n");
  string_builder_push_indent(sb, indent);
  string_builder_push_blockid(sb, block);
  string_builder_push_cstr(sb, ":");
  for (I32 irid = 0; irid < block->irs->length; irid++) {
    Ir* ir = block->irs->base[irid];
    string_builder_push_cstr(sb, "\n");
    string_builder_push_indent(sb, indent+1);
    string_builder_push_ir(sb, ir);
  }
  switch (block->kind) {
  case Block_Kind_none:
  break;
  case Block_Kind_jump:
    string_builder_push_cstr(sb, "\n");
    string_builder_push_indent(sb, indent+1);
    string_builder_push_cstr(sb, "jump ");
    string_builder_push_blockid(sb, block->jump.to_block);
  break;
  case Block_Kind_branch:
    string_builder_push_cstr(sb, "\n");
    string_builder_push_indent(sb, indent+1);
    string_builder_push_cstr(sb, "if ");
    string_builder_push_irid(sb, block->branch.cond);
    string_builder_push_cstr(sb, " then ");
    string_builder_push_blockid(sb, block->branch.nez.to_block);
    string_builder_push_cstr(sb, " else ");
    string_builder_push_blockid(sb, block->branch.eqz.to_block);
  break;
  }
}

Str_View str_view_from_funs(Arena* arena, Fun_Pool funs) {
  String_Builder sb = string_builder_begin(arena);
  for (I32 f = 0; f < funs.length; f++) {
    Fun* fun = &irgen.funs.base[f];
    string_builder_push_fun(&sb, fun);
    if (fun->kind == Fun_Kind_macro) {
      string_builder_push_cstr(&sb, " #macro");
    }
    string_builder_push_cstr(&sb, " {");

    for (I32 b = 0; b < fun->blocks->length; b++) {
      Block* block = fun->blocks->base[b];
      string_builder_push_block(&sb, block, 1);
    }
    string_builder_push_cstr(&sb, "\n");
    string_builder_push_indent(&sb, 2);
    string_builder_push_cstr(&sb, "ret");
    string_builder_push_cstr(&sb, "\n}\n");
  }
  Str_View result = string_builder_end(&sb);
  return result;
}

Cstr cstr_from_funs(Arena* arena, Fun_Pool funs) {
  Cstr result = str_view_from_funs(arena, funs).base;
  return result;
}

void irgen_print(void) {
  assert(0);
}

Blocks* irgen_blocks_perm(Blocks* temp_list) {
  I32 size = sizeof(Blocks) + temp_list->length * sizeof(Block*);
  Blocks* perm_list = arena_push(irgen.perm_arena, size);
  memcpy(perm_list, temp_list, size);
  arena_release_mark(irgen.temp_block_arena, temp_list);
  return perm_list;
}

Vars* irgen_vars_perm(Vars* temp_list) {
  I32 size = sizeof(Vars) + temp_list->length * sizeof(Var*);
  Vars* perm_list = arena_push(irgen.perm_arena, size);
  memcpy(perm_list, temp_list, size);
  arena_release_mark(irgen.temp_var_arena, temp_list);
  return perm_list;
}

Irs* irgen_irs_perm(Irs* temp_list) {
  I32 size = sizeof(Irs) + temp_list->length * sizeof(Ir*);
  Irs* perm_list = arena_push(irgen.perm_arena, size);
  memcpy(perm_list, temp_list, size);
  arena_release_mark(irgen.temp_ir_arena, temp_list);
  return perm_list;
}

Fun* irgen_fun_top(void) {
  Fun* fun = top(irgen.fun_stack);
  return fun;
}

Type* sem_var_declare(Var* var);
Var* irgen_var_new(void) {
  Fun* fun = irgen_fun_top();
  Var* var = &new(irgen.vars);
  var->cell = arena_push_zero_type(irgen.perm_arena, Cell, 1);
  var->cell->global = fun->global;
  fa_extend(irgen.temp_var_arena, fun->vars, var);
  return var;
}

Block* irgen_block_top(void) {
  Fun* fun = irgen_fun_top();
  Block* block = fun->blocks->base[fun->blocks->length-1];
  return block;
}

Ir* irgen_push(Ir ir) {
  Block* block = irgen_block_top();
  Ir* new_ir = &new(irgen.irs);
  *new_ir = ir;
  new_ir->loc = irgen.ast_loc;
  fa_extend(irgen.temp_ir_arena, block->irs, new_ir);
  return new_ir;
}

Ir* irgen_pop(void) {
  Block* block = irgen_block_top();
  Ir* new_ir = &pop(irgen.irs);
  fa_del(block->irs);
  return new_ir;
}

Ir* irgen_push_none(void) {
  Ir ir = { .kind = Ir_Kind_none };
  return irgen_push(ir);
}

Ir* irgen_push_macro_par(void) {
  Ir ir = { .kind = Ir_Kind_macro_par };
  return irgen_push(ir);
}

Ir* irgen_push_type(Ir* of) {
  Ir ir = { .kind = Ir_Kind_type, .unary = of };
  return irgen_push(ir);
}

Ir* irgen_push_int(I64 i64) {
  Ir ir = { .kind = Ir_Kind_int, .i64 = i64 };
  return irgen_push(ir);
}

Ir* irgen_push_float(F64 f64) {
  Ir ir = { .kind = Ir_Kind_float, .f64 = f64 };
  return irgen_push(ir);
}

Ir* irgen_push_arg(Var* var) {
  Ir ir = { .kind = Ir_Kind_arg, .var = var};
  return irgen_push(ir);
}

Ir* irgen_push_str(Str* str) {
  Ir ir = { .kind = Ir_Kind_str, .str = str };
  return irgen_push(ir);
}

Ir* irgen_push_var(Var* var) {
  var->loc = irgen.ast_loc;
  Ir ir = { .kind = Ir_Kind_var, .var = var };
  return irgen_push(ir);
}

Ir* irgen_push_fun(Fun* fun) {
  Ir ir = { .kind = Ir_Kind_fun, .fun = fun };
  return irgen_push(ir);
}

Ir* irgen_push_maybe_using(Str* str, Use* uses) {
  Ir ir = { .kind = Ir_Kind_maybe_using, .maybe_using = { .name = str, .uses = uses } };
  return irgen_push(ir);
}

Use* irgen_use(Ir* base) {
  Use* use = arena_push_zero(irgen.perm_arena, sizeof(Use));
       use->base  = base;
       use->depth = irgen.scope_stack.length;
       use->loc   = base->loc;
       use->next  = irgen.uses;
  irgen.uses = use;
  return use;
}

Ir* irgen_push_import(Source* source) {
  Ir ir = { .kind = Ir_Kind_import, .source = source };
  return irgen_push(ir);
}

Ir* irgen_push_unary(Ir_Kind kind, Ir* one) {
  Ir ir = { .kind = kind, .unary = one };
  return irgen_push(ir);
}

Ir* irgen_push_load(Ir* one) {
  Fun* fun = irgen_fun_top();
  Ir ir = { .kind = Ir_Kind_load, .unary = one };
  if (fun->kind == Fun_Kind_temp) {
    ir.kind = Ir_Kind_typeof_load;
  }
  return irgen_push(ir);
}

Ir* irgen_push_binary(Ir_Kind kind, Ir* one, Ir* two) {
  Ir ir = { .kind = kind, .binary = { .one = one, .two = two } };
  return irgen_push(ir);
}

Ir* irgen_push_record(Rec* rec) {
  Ir ir = { .kind = Ir_Kind_record, .rec = rec };
  return irgen_push(ir);
}

Ir* irgen_push_group(Rec* rec) {
  Ir ir = { .kind = Ir_Kind_group, .rec = rec };
  return irgen_push(ir);
}

Ir* irgen_push_meet(Rec* rec) {
  Ir ir = { .kind = Ir_Kind_meet, .rec = rec };
  return irgen_push(ir);
}

Ir* irgen_push_position_offset(Ir* record, I32 position) {
  Ir ir = { .kind = Ir_Kind_position_offset, .position = { .of = record, .at = position } };
  return irgen_push(ir);
}

Ir* irgen_push_name_offset(Ir* record,Str* name) {
  Ir ir = { .kind = Ir_Kind_name_offset, .name_offset = { .of = record, .at = name } };
  return irgen_push(ir);
}

Rec* irgen_record_new(I32 length) {
  Rec* new_record = &new(irgen.records);
  new_record->length = length;
  new_record->names  = arena_push_zero(irgen.perm_arena, length*sizeof(Str*));
  new_record->irs    = arena_push_zero(irgen.perm_arena, length*sizeof(Ir*));
  new_record->position_from_name = hash_map_init(irgen.perm_arena, length);
  return new_record;
}

Block* irgen_block_branch(Ir* cond) {
  Block* block = irgen_block_top();
  block->branch.cond = cond;
  block->kind = Block_Kind_branch;
  return block;
}

Block* irgen_block_jump(void) {
  Block* block = irgen_block_top();
  block->kind = Block_Kind_jump;
  return block;
}

void irgen_block_link_jump_to_block(Jump* jump, Block* block) {
  jump->to_block = block;
  block->preds.length++;
}

Block* irgen_block_leave(void) {
  Block* block = irgen_block_top();
  block->irs = irgen_irs_perm(block->irs);
  // NOTE: per each ir only one cast is allowed
  fa_init(irgen.perm_arena, block->sem_irs, block->irs->length*2);
  return block;
}

Block* irgen_block_new(void) {
  irgen_block_leave();
  Fun* fun = irgen_fun_top();
  Block* block = &new(irgen.blocks);
  memset(block, 0, sizeof(Block));
  block->id = fun->blocks->length;
  fa_extend(irgen.temp_block_arena, fun->blocks, block);
  fa_temp(irgen.temp_ir_arena, block->irs);
  return block;
}

Block* irgen_block_return(void) {
  Fun* fun = irgen_fun_top();
  Block* block = irgen_block_top();
  block->kind = Block_Kind_jump;
  irgen_block_link_jump_to_block(&block->jump, fun->ret_block);
  irgen_block_new();
  return block;
}

Ir* irgen_ast(Ast* ast);

void irgen_sym_put(Str* str, Sym* sym) {
  Hash_Map* scope = top(irgen.scope_stack);
  hash_map_put(scope, str, sym);
}

Sym* irgen_sym_get(Str* str) {
  for (I32 i = irgen.scope_stack.length - 1; i >= 0; i--) {
    Hash_Map* scope = irgen.scope_stack.base[i];
    Sym* sym = hash_map_get(*scope, str);
    if (sym) {
      return sym;
    }
  }
  return 0;
}

Fun* irgen_fun_temp(void) {
  Fun* fun = &new(irgen.funs_temp);
  fun->kind = Fun_Kind_temp;
  add(irgen.fun_stack, fun);
  fun->name = 0;
  {
    Block* block = &new(irgen.blocks);
    memset(block, 0, sizeof(Block));
    fa_temp(irgen.temp_ir_arena, block->irs);
    fa_temp(irgen.temp_var_arena, fun->vars);
    fa_temp(irgen.temp_block_arena, fun->blocks);
    fa_extend(irgen.temp_block_arena, fun->blocks, block);
  }
  return fun;
}

Blocks* irgen_fun_temp_end() {
  Fun* fun = top(irgen.fun_stack);
  irgen_block_leave();
  Blocks* blocks = irgen_blocks_perm(fun->blocks);
  for (I32 i = 0; i < fun->vars->length; i++) {
    Var* temp_var = fun->vars->base[i];
    temp_var->cell = arena_push_zero_type(irgen.perm_arena, Cell, 1);
    temp_var->cell->block_types = arena_push_zero(irgen.perm_arena, blocks->length * sizeof(Type*));
  }

  del(irgen.fun_stack);
  del(irgen.funs_temp);
  return blocks;
}

void irgen_var_declare(Var* var, Ast* node) {
  irgen_fun_temp();
  Ir* ir = irgen_ast(node);
  if (ir->kind == Ir_Kind_fun) {
    ir->fun->name = var->name;
  }
  var->blocks = irgen_fun_temp_end();
  var->declared_ir = ir;
  var->kind = Var_Kind_declared;
}

Hash_Map* irgen_record_enter(Ast_List* list) {
  Hash_Map* scope = hash_map_new(irgen.perm_arena, list->length);
  for (I32 i = 0; i < list->length; i++) {
    Ast* ast = list->base[i];
    if (ast->kind == Ast_Kind_declare) {
      Str* str = str_from_loc(ast->declare.lhs);
      Sym* sym = &new(irgen.syms);
      sym->loc = ast->declare.lhs;
      sym->ast = ast->declare.rhs;
      sym->kind = Sym_Kind_field;
      hash_map_put(scope, str, sym);
    }
    else if (ast->kind == Ast_Kind_use) {
      irgen_error_text(Diag_Code_unsupported_construct, irgen.ast_loc, "use inside record");
    }
  }
  add(irgen.scope_stack, scope);
  return scope;
}

void irgen_scope_enter(Ast* ast) {
  assert(ast->kind == Ast_Kind_scope);
  Ast_List* uses = ast->scope.uses;
  Ast_Decls* decls = ast->scope.decls;

  for (I32 i = 0; i < uses->length; i++) {
    Ast* use  = uses->base[i];
    Ir*  base = irgen_ast(use);
    irgen_use(base);
  }

  Hash_Map* scope = hash_map_new(irgen.perm_arena, decls->length);
  for (I32 i = 0; i < decls->length; i++) {
    Ast_Decl decl = decls->base[i];
    Str* str = str_from_loc(decl.lhs);
    Sym* sym = &new(irgen.syms);
    sym->loc = decl.lhs;
    sym->ast = decl.rhs;
    hash_map_put(scope, str, sym);
    Sym* previous = irgen_sym_get(str);
    if (previous) {
      Diag* diag = irgen_diag(Diag_Code_shadowed_declaration, sym->loc);
      if (diag) {
        diag->data.name = str;
        I32 parent = (I32)(diag - irgen.diags->base);
        Diag* note = diag_note(irgen.diags, parent, Diag_Code_previous_declaration, previous->loc);
        if (note) note->data.name = str;
      }
      irgen_fail();
    }
    if (sym->ast->kind == Ast_Kind_import) {
      // TODO: alias names for var
      sym->kind = Sym_Kind_variable;
      sym->ir = sym->ast->source->ir_var;
    }
    else {
      Var* var = irgen_var_new();
      var->kind = Var_Kind_declared;
      var->state = Var_State_unresolved;
      var->name = str;

      sym->kind = Sym_Kind_variable;
      sym->ir = irgen_push_var(var);
    }
  }
  add(irgen.scope_stack, scope);

  for (I32 i = 0; i < scope->len; i++) {
    Str* key = scope->list[i];
    Sym* sym = hash_map_get(*scope, key);
    if (sym->ast->kind != Ast_Kind_import) {
      irgen_var_declare(sym->ir->var, sym->ast);
    }
  }
}

Hash_Map* irgen_scope_leave(void) {
  Hash_Map* scope = pop(irgen.scope_stack);
  while (irgen.uses && irgen.uses->depth > irgen.scope_stack.length) {
    irgen.uses = irgen.uses->next;
  }
  return scope;
}

Fun* irgen_fun_enter(void) {
  Fun* fun = &new(irgen.funs);
  fun->ret_block = &new(irgen.blocks);
  memset(fun->ret_block, 0, sizeof(Block));
  fa_temp(irgen.temp_ir_arena, fun->ret_block->irs);
  add(irgen.fun_stack, fun);
  {
    Block* block = &new(irgen.blocks);
    memset(block, 0, sizeof(Block));
    fa_temp(irgen.temp_ir_arena, block->irs);
    fa_temp(irgen.temp_var_arena, fun->vars);
    fa_temp(irgen.temp_block_arena, fun->blocks);
    fa_extend(irgen.temp_block_arena, fun->blocks, block);
  }
  Var* ret_var = irgen_var_new();
  fun->ret_ir = irgen_push_var(ret_var);
  fun->ret_ir->var->name = str_from_cstr("__ret");
  return fun;
}

Fun* irgen_fun_leave(void) {
  Fun* fun = top(irgen.fun_stack);
  Block* block = irgen_block_top();
  block->kind = Block_Kind_jump;
  irgen_block_link_jump_to_block(&block->jump, fun->ret_block);
  irgen_block_leave();
  fun->ret_block->id = fun->blocks->length;
  fa_extend(irgen.temp_block_arena, fun->blocks, fun->ret_block);
   // NOTE: it is not needed to generate load for return variable
  // fa_temp(irgen.temp_ir_arena, fun->ret_block->irs);
  // fun->ret_load = irgen_push_unary(Ir_Kind_load, fun->ret_ir);
  fun->ret_block->irs = irgen_irs_perm(fun->ret_block->irs);
  fa_init(irgen.perm_arena, fun->ret_block->sem_irs, fun->ret_block->irs->length*2);
  fun->blocks = irgen_blocks_perm(fun->blocks);
  fun->vars = irgen_vars_perm(fun->vars);
  irgen.block_length_max = max(irgen.block_length_max, fun->blocks->length);
  del(irgen.fun_stack);
  return fun;
}

void irgen_builtin_enter(void) {
  // foreign : (c: (str:Str) -> (fun: @Type) -> @Fun)
  // len : (record: @Type) -> I32
  add(irgen.scope_stack, &irgen.builtins);
}

void irgen_builtin_leave(void) {
  irgen_scope_leave();
}

void irgen_assign(Ast* lhs, Ir* rhs) {
  switch (lhs->kind) {
  case Ast_Kind_name: {
    Str* str = str_from_loc(lhs->loc);
    Sym* sym = irgen_sym_get(str);
    if (sym) {
      if (sym->kind == Sym_Kind_variable) {
        irgen_push_binary(Ir_Kind_store, sym->ir, rhs);
      }
      else if (sym->kind == Sym_Kind_parameter) {
        irgen_push_binary(Ir_Kind_store, sym->ir, rhs);
      }
      else {
        irgen_error_name(Diag_Code_not_assignable, lhs->loc, str);
      }
    }
    else if (irgen.uses) {
      Ir* var = irgen_push_maybe_using(str, irgen.uses);
      irgen_push_binary(Ir_Kind_store, var, rhs);
    }
    else {
      irgen_error_name(Diag_Code_undefined_name, lhs->loc, str);
    }
  } break;
  case Ast_Kind_declare: {
    Str* str = str_from_loc(lhs->declare.lhs);
    Sym* sym = irgen_sym_get(str);
    if (sym) {
      Diag* diag = irgen_diag(Diag_Code_shadowed_declaration, lhs->loc);
      if (diag) {
        diag->data.name = str;
        I32 parent = (I32)(diag - irgen.diags->base);
        Diag* note = diag_note(irgen.diags, parent, Diag_Code_previous_declaration, sym->loc);
        if (note) note->data.name = str;
      }
      irgen_fail();
    }
    else {
      Var* var = irgen_var_new();
      var->name = str;
      sym = arena_push_zero(irgen.perm_arena, sizeof(Sym));
      sym->kind = Sym_Kind_variable;
      sym->ast = 0;
      sym->loc = lhs->loc;
      sym->ir = irgen_push_var(var);
      irgen_var_declare(var, lhs->declare.rhs);
      irgen_sym_put(var->name, sym);
      irgen_push_binary(Ir_Kind_store, sym->ir, rhs);
    }
  } break;
  case Ast_Kind_record: {
    if (rhs->kind == Ir_Kind_load || rhs->kind == Ir_Kind_typeof_load) {
      rhs = rhs->unary;
    }
    for (I32 i = 0; i < lhs->list->length; i++) {
      Ir* offset = irgen_push_position_offset(rhs, i);
      Ir* at = irgen_push_unary(Ir_Kind_load, offset);
      Ast* ast = lhs->list->base[i];
      irgen_assign(ast, at);
    }
  } break;
  case Ast_Kind_meet: {
    irgen_error_simple(Diag_Code_invalid_assignment_target, lhs->loc);
  } break;
  default : {
    Ir* lhs_ir = irgen_ast(lhs);
    if (lhs_ir->kind == Ir_Kind_load || lhs_ir->kind == Ir_Kind_typeof_load) {
      lhs_ir->kind = Ir_Kind_store;
      lhs_ir->binary.two = rhs;
    }
    else {
      irgen_error_simple(Diag_Code_invalid_assignment_target, lhs->loc);
    }
  } break;
  }
}

Ir* irgen_ast(Ast* ast) {
  Loc saved_loc = irgen.ast_loc;
  irgen.ast_loc = ast->loc;
  assert(ast->loc.source);
  Ir* result = 0;
  switch (ast->kind) {
  case Ast_Kind_error: {
    irgen.ast_loc = saved_loc;
    return 0;
  } break;
  case Ast_Kind_use: {
    assert(0);
  } break;
  case Ast_Kind_int: {
    I64 i64 = i64_from_loc(ast->loc);
    result = irgen_push_int(i64);
  } break;
  case Ast_Kind_float: {
    F64 f64 = f64_from_loc(ast->loc);
    result = irgen_push_float(f64);
  } break;
  case Ast_Kind_str: {
    Str_View sv = str_view_from_loc(ast->loc);
    sv.base   += 1;
    sv.length -= 2;
    Str* str = str_from_str_view(sv);
    result = irgen_push_str(str);
  } break;
  case Ast_Kind_name: {
    Str* str = str_from_loc(ast->loc);
    Sym* sym = irgen_sym_get(str);
    if (sym) {
      if (sym->kind == Sym_Kind_variable) {
        result = irgen_push_load(sym->ir);
      }
      else if (sym->kind == Sym_Kind_parameter) {
        result = sym->ir;
      }
      else if (sym->kind == Sym_Kind_constant) {
        result = sym->ir;
      }
      else if (sym->kind == Sym_Kind_field) {
        if (!sym->ir) {
          sym->ir = irgen_ast(sym->ast);
        }
        result = sym->ir;
      }
      else {
        irgen_error_name(Diag_Code_undefined_name, ast->loc, str);
      }
    }
    else {
      Ir* maybe = irgen_push_maybe_using(str, irgen.uses);
      result = irgen_push_load(maybe);
    }
  } break;
  case Ast_Kind_import: {
    result = irgen_push_import(ast->source);
  } break;
  case Ast_Kind_dot: {
    Ir* lhs = irgen_ast(ast->binary.lhs);
    if (ast->binary.rhs->kind == Ast_Kind_name) {
      Str* str = str_from_loc(ast->binary.rhs->loc);
      if (lhs->kind == Ir_Kind_load || lhs->kind == Ir_Kind_typeof_load) {
        lhs->kind = Ir_Kind_name_offset;
        lhs->name_offset.of = lhs->unary;
        lhs->name_offset.at = str;
        result = irgen_push_load(lhs);
      }
      else {
        result = irgen_push_name_offset(lhs, str);
      }
    }
    else if (ast->binary.rhs->kind == Ast_Kind_int) {
      I64 i64 = i64_from_loc(ast->binary.rhs->loc);
      if (lhs->kind == Ir_Kind_load || lhs->kind == Ir_Kind_typeof_load) {
        lhs->kind = Ir_Kind_position_offset;
        lhs->position.of = lhs->unary;
        lhs->position.at = i64;
        result = irgen_push_load(lhs);
      }
      else {
        result = irgen_push_position_offset(lhs, i64);
      }
    }
    else {
      irgen_error_simple(Diag_Code_invalid_field_access, ast->binary.rhs->loc);
    }
  } break;
  case Ast_Kind_assign: {
    Ir* rhs = irgen_ast(ast->binary.rhs);
    irgen_assign(ast->binary.lhs, rhs);
  } break;
  case Ast_Kind_group: {
    irgen_scope_enter(ast->binary.lhs);
    irgen_ast(ast->binary.rhs);

    Hash_Map* scope = irgen_scope_leave();
    Rec* rec = irgen_record_new(scope->len);
    for (I32 j = 0; j < scope->len; j++) {
      Str* str = scope->list[j];
      Sym* sym = hash_map_get(*scope, str);
      rec->names[j] = str;
      rec->irs[j]   = irgen_push_load(sym->ir);
      hash_map_put_i32(&rec->position_from_name, str, j);
    }

    result = irgen_push_group(rec);
  } break;
  case Ast_Kind_record: {
    Rec* rec = irgen_record_new(ast->list->length);
    Hash_Map* scope = irgen_record_enter(ast->list);

    for (I32 i = 0; i < ast->list->length; i++) {
      Ast* field_node = ast->list->base[i];
      if (field_node->kind == Ast_Kind_declare) {
        Str* str = str_from_loc(field_node->declare.lhs);
        Sym* sym = hash_map_get(*scope, str);
        if (!sym->ir) {
          sym->ir = irgen_ast(field_node->declare.rhs);
        }
        hash_map_put_i32(&rec->position_from_name, str, i);
        rec->names[i] = str;
        rec->irs[i]   = sym->ir;
      }
      else {
        Ir* ir = irgen_ast(field_node);
        rec->irs[i] = ir;
      }
    }

    irgen_scope_leave();
    result = irgen_push_record(rec);
  } break;

  case Ast_Kind_declare: {
    Rec* record = irgen_record_new(1);
    Str* str = str_from_loc(ast->declare.lhs);
    Ir* ir = irgen_ast(ast->declare.rhs);
    hash_map_put_i32(&record->position_from_name, str, 0);
    record->names[0] = str;
    record->irs[0]   = ir;
    result = irgen_push_record(record);
  } break;

  case Ast_Kind_scope: {
    irgen_scope_enter(ast);
  } break;
  case Ast_Kind_block_value: {
    irgen_scope_enter(ast->binary.lhs);

    Var* block_var = irgen_var_new();
    block_var->name = str_from_cstr("__block");
    Ir* block_ir = irgen_push_var(block_var);
    irgen_push_binary(Ir_Kind_store, block_ir, irgen.irid_none);

    irgen_ast(ast->binary.rhs);
    result = irgen_push_load(block_ir);

    irgen_scope_leave();
    // arena_release_mark(irgen.temp_block_arena, irgen.unresolved_breaks);
  } break;
  case Ast_Kind_block: {
    irgen_scope_enter(ast->binary.lhs);
    irgen_ast(ast->binary.rhs);
    irgen_scope_leave();
  } break;
  case Ast_Kind_list: {
    for (I32 i = 0; i < ast->list->length; i++) {
      Ast* node = ast->list->base[i];
      irgen_ast(node);
    }
  } break;
  case Ast_Kind_ptr: {
    Ir* unary = irgen_ast(ast->unary);

    if (unary->kind == Ir_Kind_load) {
      unary->kind = Ir_Kind_typeof_load;
    }

    result = irgen_push_unary(Ir_Kind_ptr, unary);
  } break;
  case Ast_Kind_subscript: {
    Ir* rhs = irgen_ast(ast->binary.rhs);
    Ir* lhs = irgen_ast(ast->binary.lhs);
    if (lhs->kind == Ir_Kind_load || lhs->kind == Ir_Kind_typeof_load) {
      Ir* ptr_loaded = lhs->unary;
      irgen_pop();
      Ir* offset = irgen_push_binary(Ir_Kind_ptr_offset, ptr_loaded, rhs);
      result = irgen_push_unary(Ir_Kind_load, offset);
    }
    else {
      Var* var = irgen_var_new();
           var->kind   = Var_Kind_none;
           var->state  = Var_State_unresolved;
           var->name   = irgen.str_anon;
           var->declared_ir = lhs;
      Ir* ir_var = irgen_push_var(var);
      irgen_push_binary(Ir_Kind_store, ir_var, lhs);
      Ir* offset = irgen_push_binary(Ir_Kind_ptr_offset, ir_var, rhs);
      result = irgen_push_unary(Ir_Kind_load, offset);
    }
  } break;
  case Ast_Kind_pre_inc: {
    Ir* before = irgen_ast(ast->unary);
    Ir* one    = irgen_push_int(1);
    Ir* after  = irgen_push_binary(Ir_Kind_add, before, one);
    irgen_assign(ast->unary, after);
    result = after;
  } break;
  case Ast_Kind_pre_dec: {
    Ir* before = irgen_ast(ast->unary);
    Ir* one    = irgen_push_int(1);
    Ir* after  = irgen_push_binary(Ir_Kind_sub, before, one);
    irgen_assign(ast->unary, after);
    result = after;
  } break;
  case Ast_Kind_suf_inc: {
    Ir* before = irgen_ast(ast->unary);
    Ir* one    = irgen_push_int(1);
    Ir* after  = irgen_push_binary(Ir_Kind_add, before, one);
    irgen_assign(ast->unary, after);
    result = before;
  } break;
  case Ast_Kind_suf_dec: {
    Ir* before = irgen_ast(ast->unary);
    Ir* one    = irgen_push_int(1);
    Ir* after  = irgen_push_binary(Ir_Kind_sub, before, one);
    irgen_assign(ast->unary, after);
    result = before;
  } break;
  case Ast_Kind_span:
  case Ast_Kind_load:
  case Ast_Kind_pos: case Ast_Kind_neg:
  {
    Ir* unary = irgen_ast(ast->unary);
    result = irgen_push_unary((Ir_Kind)ast->kind | Ir_Flag_unary, unary);
  } break;
  case Ast_Kind_run: {
    irgen_builtin_enter();
    Ir* unary = irgen_ast(ast->unary);
    result = irgen_push_unary((Ir_Kind)ast->kind | Ir_Flag_unary, unary);
    irgen_builtin_leave();
  } break;
  case Ast_Kind_meet:
  case Ast_Kind_call:
  case Ast_Kind_array:
  case Ast_Kind_eq: case Ast_Kind_ne:
  case Ast_Kind_le: case Ast_Kind_lt:
  case Ast_Kind_ge: case Ast_Kind_gt:
  case Ast_Kind_or: case Ast_Kind_xor: case Ast_Kind_and:
  case Ast_Kind_mul:
  case Ast_Kind_div: case Ast_Kind_rem:
  case Ast_Kind_join: case Ast_Kind_range:
  case Ast_Kind_add: case Ast_Kind_sub: {
    Ir* lhs = irgen_ast(ast->binary.lhs);
    Ir* rhs = irgen_ast(ast->binary.rhs);
    result = irgen_push_binary((Ir_Kind)ast->kind | Ir_Flag_binary, lhs, rhs);
  } break;
  case Ast_Kind_logic_or: {
    /*
    if A then .true else .rhs
    .true:
      store 1
    jump merge
    .rhs:
    if B then .true else .false
    .false:
      store 0
    jump merge
    .merge:
    */
    Var* or_var = irgen_var_new();
    or_var->name = str_from_cstr("__or_result");
    Ir* or_var_ir = irgen_push_var(or_var);
    Ir* false_value = irgen_push_int(0);
    Ir* true_value = irgen_push_int(1);
    or_var->declared_ir = irgen_push_binary(Ir_Kind_range, false_value, true_value);

    Ast* lhs = ast->binary.lhs;
    Ir* lhs_ir = irgen_ast(lhs);
    Ast* rhs = ast->binary.rhs;
    Block* lhs_branch_from_block = irgen_block_branch(lhs_ir);

    Block* true_block = irgen_block_new();
    irgen_block_link_jump_to_block(&lhs_branch_from_block->branch.nez, true_block);
    irgen_push_binary(Ir_Kind_store, or_var_ir, true_value);

    Block* jump_from_true_block = irgen_block_jump();
    Block* lhs_eqz_block = irgen_block_new();
    irgen_block_link_jump_to_block(&lhs_branch_from_block->branch.eqz, lhs_eqz_block);


    Ir* rhs_ir = irgen_ast(rhs);
    Block* rhs_branch_from_block = irgen_block_branch(rhs_ir);
    irgen_block_link_jump_to_block(&rhs_branch_from_block->branch.nez, true_block);

    Block* false_block = irgen_block_new();
    irgen_block_link_jump_to_block(&rhs_branch_from_block->branch.eqz, false_block);
    irgen_push_binary(Ir_Kind_store, or_var_ir, false_value);

    Block* jump_from_false_block = irgen_block_jump();
    Block* merge_block = irgen_block_new();
    irgen_block_link_jump_to_block(&jump_from_true_block->jump,  merge_block);
    irgen_block_link_jump_to_block(&jump_from_false_block->jump, merge_block);

    // NOTE: logic_or takes 3 operands.
    // To avoid allocation for the third operand 3 Ir are created.
    // logic ir is not attached to any block
    Ir* value = irgen_push_unary(Ir_Kind_load, or_var_ir);
    Ir* logic = &new(irgen.irs);
    logic->binary.one = lhs_ir;
    logic->binary.two = rhs_ir;
    result = irgen_push_binary(Ir_Kind_logic_or, logic, value);
  } break;
  case Ast_Kind_logic_and: {
    /*
    if A then .rhs else .false
    .rhs:
    if B then .true else .false
    .true:
      store 1
    jump merge
    .false:
      store 0
    jump merge
    .merge:
      result = logic_and A B value
    */
    Var* and_var = irgen_var_new();
    and_var->name = str_from_cstr("__and_result");
    Ir* and_var_ir = irgen_push_var(and_var);
    Ir* false_value = irgen_push_int(0);
    Ir* true_value = irgen_push_int(1);
    and_var->declared_ir = irgen_push_binary(Ir_Kind_range, false_value, true_value);

    Ast* lhs = ast->binary.lhs;
    Ast* rhs = ast->binary.rhs;

    Ir* lhs_ir = irgen_ast(lhs);
    Block* lhs_branch_from_block = irgen_block_branch(lhs_ir);

    Block* rhs_block = irgen_block_new();
    irgen_block_link_jump_to_block(&lhs_branch_from_block->branch.nez, rhs_block);

    Ir* rhs_ir = irgen_ast(rhs);
    Block* rhs_branch_from_block = irgen_block_branch(rhs_ir);
    Block* true_block = irgen_block_new();
    irgen_push_binary(Ir_Kind_store, and_var_ir, true_value);
    irgen_block_link_jump_to_block(&rhs_branch_from_block->branch.nez, true_block);
    Block* jump_from_true_block = irgen_block_jump();

    Block* false_block = irgen_block_new();
    irgen_block_link_jump_to_block(&lhs_branch_from_block->branch.eqz, false_block);
    irgen_block_link_jump_to_block(&rhs_branch_from_block->branch.eqz, false_block);
    irgen_push_binary(Ir_Kind_store, and_var_ir, false_value);
    Block* jump_from_false_block = irgen_block_jump();

    Block* merge_block = irgen_block_new();
    irgen_block_link_jump_to_block(&jump_from_true_block->jump,  merge_block);
    irgen_block_link_jump_to_block(&jump_from_false_block->jump, merge_block);

    // NOTE: logic_and takes 3 operands.
    // To avoid allocation for the third operand 3 Ir are created.
    // logic ir is not attached to any block
    Ir* value = irgen_push_unary(Ir_Kind_load, and_var_ir);
    Ir* logic = &new(irgen.irs);
    logic->binary.one = lhs_ir;
    logic->binary.two = rhs_ir;
    result = irgen_push_binary(Ir_Kind_logic_and, logic, value);
  } break;
  case Ast_Kind_if: {
    Ast* cond = ast->binary.lhs;
    Ast* then = ast->binary.rhs;
    Ir* cond_ir = irgen_ast(cond);
    Block* branch_from_block = irgen_block_branch(cond_ir);
    Block* nez_block = irgen_block_new();
    irgen_block_link_jump_to_block(&branch_from_block->branch.nez, nez_block);
    irgen_ast(then);
    Block* jump_from_block = irgen_block_jump();
    Block* eqz_block = irgen_block_new();
    irgen_block_link_jump_to_block(&jump_from_block->jump, eqz_block);
    irgen_block_link_jump_to_block(&branch_from_block->branch.eqz, eqz_block);
  } break;
  case Ast_Kind_else: {
    Ast* cond = ast->binary.lhs->binary.lhs;
    Ast* then_node = ast->binary.lhs->binary.rhs;
    Ast* else_node = ast->binary.rhs;
    Ir* cond_ir = irgen_ast(cond);
    Block* branch_from_block = irgen_block_branch(cond_ir);
    Block* nez_block = irgen_block_new();
    irgen_block_link_jump_to_block(&branch_from_block->branch.nez, nez_block);
    irgen_ast(then_node);
    Block* jump_from_nez = irgen_block_jump();
    Block* eqz_block = irgen_block_new();
    irgen_block_link_jump_to_block(&branch_from_block->branch.eqz, eqz_block);
    irgen_ast(else_node);
    Block* jump_from_eqz = irgen_block_jump();
    Block* merge_block = irgen_block_new();
    irgen_block_link_jump_to_block(&jump_from_eqz->jump, merge_block);
    irgen_block_link_jump_to_block(&jump_from_nez->jump, merge_block);
  } break;
  case Ast_Kind_if_value: {
    irgen_error_text(Diag_Code_unsupported_construct, ast->loc, "an if expression used as a value");
  } break;

  case Ast_Kind_else_value: {
    Var* else_var = irgen_var_new();
    else_var->name = str_from_cstr("__else");
    Ir* else_ir = irgen_push_var(else_var);
    irgen_push_binary(Ir_Kind_store, else_ir, irgen.irid_none);

    Ast* cond = ast->binary.lhs->binary.lhs;
    Ast* then_node = ast->binary.lhs->binary.rhs;
    Ast* else_node = ast->binary.rhs;
    Ir* cond_ir = irgen_ast(cond);
    Block* branch_from_block = irgen_block_branch(cond_ir);
    Block* nez_block = irgen_block_new();
    irgen_block_link_jump_to_block(&branch_from_block->branch.nez, nez_block);
    Ir* if_value = irgen_ast(then_node);
    irgen_push_binary(Ir_Kind_store, else_ir, if_value);
    Block* jump_from_nez = irgen_block_jump();
    Block* eqz_block = irgen_block_new();
    irgen_block_link_jump_to_block(&branch_from_block->branch.eqz, eqz_block);
    Ir* else_value = irgen_ast(else_node);
    irgen_push_binary(Ir_Kind_store, else_ir, else_value);
    Block* jump_from_eqz = irgen_block_jump();
    Block* merge_block = irgen_block_new();
    irgen_block_link_jump_to_block(&jump_from_eqz->jump, merge_block);
    irgen_block_link_jump_to_block(&jump_from_nez->jump, merge_block);

    result = irgen_push_unary(Ir_Kind_load, else_ir);
  } break;

  case Ast_Kind_while: {
    Ast* cond = ast->binary.lhs;
    Ast* then = ast->binary.rhs;
    Block* while_entry    = irgen_block_jump();
    Block* while_header   = irgen_block_new();
    irgen_block_link_jump_to_block(&while_entry->jump, while_header);
    Ir* cond_ir = irgen_ast(cond);
    Block* branch_from_header = irgen_block_branch(cond_ir);
    Block* body_entry         = irgen_block_new(); // not equal zero
    irgen_block_link_jump_to_block(&branch_from_header->branch.nez, body_entry);
                                irgen_ast(then);
    Block* jump_from_body_to_header = irgen_block_jump();
    irgen_block_link_jump_to_block(&jump_from_body_to_header->jump, while_header);
    Block* while_exit           = irgen_block_new(); // equal zero
    irgen_block_link_jump_to_block(&branch_from_header->branch.eqz, while_exit);
  } break;
  case Ast_Kind_for: {
    Ast* lhs = ast->binary.lhs;
    Ast* rhs = ast->binary.rhs;
    Ast* min = 0;
    Ast* max = 0;
    Hash_Map* scope = hash_map_new(irgen.perm_arena, 1);
    add(irgen.scope_stack, scope);
    Var* var = irgen_var_new();
    Sym* sym = &new(irgen.syms);
    sym->kind = Sym_Kind_variable;
    sym->loc = lhs->loc;
    sym->ir = irgen_push_var(var);
    if (lhs->kind == Ast_Kind_declare) {
      // for name : exp statement
      var->name = str_from_loc(lhs->declare.lhs);

      if (lhs->declare.rhs->kind == Ast_Kind_range) {
        // for name : min..max statement
        min = lhs->declare.rhs->binary.lhs;
        max = lhs->declare.rhs->binary.rhs;
      }
      else {
        // for name : max statement
        min = 0;
        max = lhs->declare.rhs;
      }
    }
    else {
      // for max statement
      min = 0;
      max = lhs;
      var->name = irgen.str_iter;
    }
    irgen_sym_put(var->name, sym);
    {
      Ir* ir_min = min ? irgen_ast(min) : irgen_push_int(0);
      irgen_fun_temp();
      Ir* ir_max = irgen_ast(max);
      Ir* range = irgen_push_binary(Ir_Kind_range, ir_min, ir_max);
      var->blocks = irgen_fun_temp_end();
      var->declared_ir = range;
      var->kind = Var_Kind_declared;
      irgen_push_binary(Ir_Kind_store, sym->ir, ir_min);
    }

    Block* for_entry    = irgen_block_jump();
    Block* for_header   = irgen_block_new();
    irgen_block_link_jump_to_block(&for_entry->jump, for_header);
    Ir* ir_max = irgen_ast(max);
    Ir* load_var = irgen_push_unary(Ir_Kind_load, sym->ir);
    Ir* cond_ir = irgen_push_binary(Ir_Kind_lt, load_var, ir_max);
    Block* branch_from_header = irgen_block_branch(cond_ir);
    Block* body_entry         = irgen_block_new(); // not equal zero
    irgen_block_link_jump_to_block(&branch_from_header->branch.nez, body_entry);
                                irgen_ast(rhs);
    Ir* load_var_prev = irgen_push_unary(Ir_Kind_load, sym->ir);
    Ir* ir_one        = irgen_push_int(1);
    Ir* ir_increment = irgen_push_binary(Ir_Kind_add, load_var_prev, ir_one);
    irgen_push_binary(Ir_Kind_store, sym->ir, ir_increment);
    Block* jump_from_body_to_header = irgen_block_jump();
    irgen_block_link_jump_to_block(&jump_from_body_to_header->jump, for_header);
    Block* for_exit           = irgen_block_new(); // equal zero
    irgen_block_link_jump_to_block(&branch_from_header->branch.eqz, for_exit);

    irgen_scope_leave();
  } break;
  case Ast_Kind_fun: {
    Fun* fun = irgen_fun_enter();
    Var* arg_var = irgen_var_new();
    fun->name = irgen.str_anon;
    Hash_Map scope;
    {
      Ast* lhs = ast->binary.lhs->binary.lhs;
      if (lhs->kind == Ast_Kind_record) {
        scope = hash_map_init(irgen.perm_arena, lhs->list->length);
        add(irgen.scope_stack, &scope);
        arg_var->name = str_from_cstr("__arg");
        fun->arg_var = irgen_push_arg(arg_var);
        irgen_var_declare(arg_var, lhs);
        Rec* rec = fun->arg_var->var->declared_ir->rec;
        for (I32 i = 0; i < rec->length; i++) {
          Str* name = rec->names[i];
          Sym* sym = arena_push_zero(irgen.perm_arena, sizeof(Sym));
          sym->kind = Sym_Kind_variable;
          sym->loc = fun->arg_var->loc;
          sym->ir = irgen_push_position_offset(fun->arg_var, i);
          irgen_sym_put(name, sym);
        }

      }
      else if (lhs->kind == Ast_Kind_declare) {
        scope = hash_map_init(irgen.perm_arena, 1);
        add(irgen.scope_stack, &scope);
        arg_var->name = str_from_loc(lhs->declare.lhs);
        Sym* sym = arena_push_zero(irgen.perm_arena, sizeof(Sym));
        sym->kind = Sym_Kind_variable;
        sym->ast = lhs->declare.rhs;
        sym->loc = lhs->loc;
        sym->ir = irgen_push_arg(arg_var);
        fun->arg_var = sym->ir;
        irgen_var_declare(arg_var, lhs->declare.rhs);
        irgen_sym_put(arg_var->name, sym);
      }
      else if (lhs->kind == Ast_Kind_name) {
        scope = hash_map_init(irgen.perm_arena, 1);
        add(irgen.scope_stack, &scope);
        arg_var->name = str_from_loc(lhs->loc);
        Sym* sym = arena_push_zero(irgen.perm_arena, sizeof(Sym));
        sym->kind = Sym_Kind_parameter;
        sym->loc = lhs->loc;
        sym->ir   = irgen_push_macro_par();
        fun->arg_var = sym->ir;
        fun->kind = Fun_Kind_macro;
        irgen_sym_put(arg_var->name, sym);
      }
      else {
        irgen_error_text(Diag_Code_invalid_function_parameter, lhs->loc, "a function parameter must be a record");
      }
    }
    if (ast->binary.rhs) {
      irgen_var_declare(fun->ret_ir->var, ast->binary.lhs->binary.rhs);
      Ir* ir_rhs = irgen_ast(ast->binary.rhs);
      if (ir_rhs) {
        irgen_push_binary(Ir_Kind_store, fun->ret_ir, ir_rhs);
      }
    }
    else {
      Ir* ir_rhs = irgen_ast(ast->binary.lhs->binary.rhs);
      if (ir_rhs) {
        irgen_push_binary(Ir_Kind_store, fun->ret_ir, ir_rhs);
      }
    }

    irgen_fun_leave();
    irgen_scope_leave();
    result = irgen_push_fun(fun);
  } break;
  case Ast_Kind_return: {
    Fun* fun = irgen_fun_top();
    Ir* none = irgen.irid_none;
    result = irgen_push_binary(Ir_Kind_store, fun->ret_ir, none);
    irgen_block_return();
  } break;
  case Ast_Kind_return_value: {
    Fun* fun = irgen_fun_top();
    Ir* ret = irgen_ast(ast->unary);
    result = irgen_push_binary(Ir_Kind_store, fun->ret_ir, ret);
    irgen_block_return();
  } break;
  case Ast_Kind_break: case Ast_Kind_break_value:
    irgen_error_text(Diag_Code_unsupported_construct, ast->loc, "break");
    break;
  case Ast_Kind_none: {
    irgen_error_text(Diag_Code_unsupported_construct, ast->loc, "an empty expression");
  } break;
  }
  irgen.ast_loc = saved_loc;
  return result;
}

Fun_Pool irgen_ast_root(Sources sources, Arena* arena, Ast* ast) {
  Arena* temp_block_arena = arena_init(arena->capacity);
  Arena* temp_var_arena   = arena_init(arena->capacity);
  Arena* temp_ir_arena    = arena_init(arena->capacity);
  irgen.perm_arena       = arena;
  irgen.temp_block_arena = temp_block_arena;
  irgen.temp_var_arena   = temp_var_arena;
  irgen.temp_ir_arena    = temp_ir_arena;
  irgen.diags = &sources.diags;

  {
    irgen.str_count = (&irgen.str_end - &irgen.str_begin - 1);
    I32 char_count = irgen.str_count * 32;
    str_init(sources.char_count + char_count, sources.str_count + irgen.str_count);
  }

  irgen.str_nil  = str_from_cstr("");
  irgen.str_anon = str_from_cstr("__anon");
  irgen.str_iter = str_from_cstr("__iter");

  {
    irgen.irid_count = (&irgen.irid_end - &irgen.irid_begin - 1);
    irgen.builtins = hash_map_init(irgen.perm_arena, irgen.irid_count);
  }

  irgen.funs        = pool(irgen.perm_arena, Fun,      sources.ast_count);
  irgen.funs_temp   = pool(irgen.perm_arena, Fun,      sources.ast_count);
  irgen.syms        = pool(irgen.perm_arena, Sym,      sources.ast_count);
  irgen.vars        = pool(irgen.perm_arena, Var,      sources.ast_count);
  irgen.blocks      = pool(irgen.perm_arena, Block,    sources.ast_count);
  irgen.irs         = pool(irgen.perm_arena, Ir,       3*sources.ast_count + irgen.irid_count);
  irgen.records     = pool(irgen.perm_arena, Rec,      sources.ast_count);
  irgen.fun_stack   = pool(irgen.temp_block_arena, Fun_Ref,      sources.ast_count);
  irgen.scope_stack = pool(irgen.temp_block_arena, Hash_Map_Ref, sources.ast_count);
  irgen.uses        = 0;

  {
    irgen.irid_len = &new(irgen.irs);
    irgen.irid_len->kind = Ir_Kind_len;
    irgen.str_len = str_from_cstr("len");
    Sym* sym = arena_push_zero(irgen.perm_arena, sizeof(Sym));
    sym->kind = Sym_Kind_constant;
    sym->ir = irgen.irid_len;
    hash_map_put(&irgen.builtins, irgen.str_len, sym);
  }

  {
    irgen.irid_bits = &new(irgen.irs);
    irgen.irid_bits->kind = Ir_Kind_bits;
    irgen.str_bits = str_from_cstr("bits");
    Sym* sym = arena_push_zero(irgen.perm_arena, sizeof(Sym));
    sym->kind = Sym_Kind_constant;
    sym->ir = irgen.irid_bits;
    hash_map_put(&irgen.builtins, irgen.str_bits, sym);
  }

  {
    irgen.irid_type = &new(irgen.irs);
    irgen.irid_type->kind = Ir_Kind_type;
    irgen.str_type = str_from_cstr("type");
    Sym* sym = arena_push_zero(irgen.perm_arena, sizeof(Sym));
    sym->kind = Sym_Kind_constant;
    sym->ir = irgen.irid_type;
    hash_map_put(&irgen.builtins, irgen.str_type, sym);
  }

  {
    irgen.irid_float = &new(irgen.irs);
    irgen.irid_float->kind = Ir_Kind_ieee;
    irgen.str_float = str_from_cstr("float");
    Sym* sym = arena_push_zero(irgen.perm_arena, sizeof(Sym));
    sym->kind = Sym_Kind_constant;
    sym->ir = irgen.irid_float;
    hash_map_put(&irgen.builtins, irgen.str_float, sym);
  }

  {
    irgen.irid_foreign = &new(irgen.irs);
    irgen.irid_foreign->kind = Ir_Kind_foreign;
    irgen.str_foreign = str_from_cstr("foreign");
    Sym* sym = arena_push_zero(irgen.perm_arena, sizeof(Sym));
    sym->kind = Sym_Kind_constant;
    sym->ir = irgen.irid_foreign;
    hash_map_put(&irgen.builtins, irgen.str_foreign, sym);
  }

  Arena* temp = arena_init(arena->capacity);
  sem.perm_arena = arena;
  sem.temp_arena = temp;
  sem.diags = &sources.diags;
  sem.current_ir = 0;
  sem.current_block = 0;
  sem.sccid = 0;
  sem.scc_stack = arena_push(arena, sizeof(Blocks) + sizeof(Block*)*irgen.blocks.length);
  sem.scc_stack->length = 0;
  sem.type_of_irs = arena_push_zero_type(arena, Type*, 3 * sources.ast_count);
  sem.types = pool(arena, Type, 3 * sources.ast_count);

  sem.elements = arena_push_type(arena, I32, 3 * sources.ast_count);

  fa_init(sem.perm_arena, sem.foreign_funs, sources.ast_count);
  fa_add(sem.foreign_funs, 0);

  sem.type_set      = hash_set_init(arena, sources.ast_count);
  sem.type_type_set = hash_set_init(arena, sources.ast_count);
  sem.record_set    = hash_set_init(arena, sources.ast_count);
  sem.scalar_set    = hash_set_init(arena, sources.ast_count);
  sem.pointer_set   = hash_set_init(arena, sources.ast_count);
  sem.array_set     = hash_set_init(arena, sources.ast_count);
  sem.span_set      = hash_set_init(arena, sources.ast_count);
  sem.function_set  = hash_set_init(arena, sources.ast_count);
  sem.join_set      = hash_set_init(arena, sources.ast_count);

  sem.type_none = &new(sem.types);
  sem.type_none->kind = Type_Kind_none;
  sem.type_undef = &new(sem.types);
  sem.type_undef->kind = Type_Kind_undefined;

  sem.type_empty_record = &new(sem.types);
  sem.type_empty_record->kind = Type_Kind_record;
  sem.type_empty_record->record = arena_push(sem.perm_arena, sizeof(Record));
  sem.type_empty_record->record->length = 0;

  sem.fun_bits = &new(sem.types);
  sem.fun_bits->kind = Type_Kind_none;
  type_of_ir_put(irgen.irid_bits, sem.fun_bits);

  sem.fun_float = &new(sem.types);
  sem.fun_float->kind = Type_Kind_none;
  type_of_ir_put(irgen.irid_float, sem.fun_float);

  sem.fun_len = &new(sem.types);
  sem.fun_len->kind = Type_Kind_none;
  type_of_ir_put(irgen.irid_len, sem.fun_len);

  sem.fun_type_type = &new(sem.types);
  sem.fun_type_type->kind = Type_Kind_none;
  type_of_ir_put(irgen.irid_type, sem.fun_type_type);

  {
    sem.str_c = str_from_cstr("c");

    sem.fun_foreign_c = &new(sem.types);
    sem.fun_foreign_c->kind = Type_Kind_none;
    Record* record_foreign = type_record_init(1);
    record_foreign->types[0] = sem.fun_foreign_c;
    record_foreign->names[0] = sem.str_c;
    hash_map_put_i32(&record_foreign->position_from_name, sem.str_c, 0);
    sem.rec_foreign = type_record(record_foreign);
    type_of_ir_put(irgen.irid_foreign, sem.rec_foreign);
  }

  sem.bytes_range = type_range(I8_MIN, I8_MAX);

  sem.type_len      = type_size_defined(64, type_range(0, I64_MAX));
  sem.type_zero     = type_int(0);
  sem.type_one      = type_int(1);
  sem.type_zero_one = type_range(0, 1);

  sem.str_ptr = str_from_cstr("ptr");

  {
    irgen.str_main = str_from_cstr("main");
    irgen.ast_loc  = ast->loc;
    Fun* fun = irgen_fun_enter();
         fun->name = irgen.str_main;
         fun->global = true;

    Var* arg_var = irgen_var_new();
         arg_var->name = str_from_cstr("__arg");
    fun->arg_var = irgen_push_arg(arg_var);

    Ast* node = arena_push(irgen.perm_arena, sizeof(Ast));
         node->kind = Ast_Kind_record;
         node->loc  = ast->loc;
         node->list = arena_push_zero(irgen.perm_arena, sizeof(Ast_List));
    irgen_var_declare(arg_var, node);
  }
  irgen.irid_none = irgen_push_none();

  if (setjmp(irgen.fatal) != 0) {
    irgen.fatal_ready = false;
    arena_free(temp);
    arena_free(irgen.temp_block_arena);
    arena_free(irgen.temp_var_arena);
    arena_free(irgen.temp_ir_arena);
    return (Fun_Pool){0};
  }
  irgen.fatal_ready = true;
  sem.fatal_ready   = true;

  for (I32 i = 0; i < sources.pool.length; i++) {
    Source* source = &sources.pool.base[i];
    if (source->ast) {
      Var* var = irgen_var_new();
      var->state = Var_State_unresolved;
      var->cell->global = true;
      var->name = source->path;
      source->ir_var = irgen_push_var(var);
    }
  }

  for (I32 i = 0; i < sources.pool.length; i++) {
    Source* source = &sources.pool.base[i];
    if (source->ast) {
      irgen_scope_enter(source->ast->binary.lhs);
      irgen_fun_temp();

      Loc saved = irgen.ast_loc;
      Hash_Map* scope = irgen_scope_leave();
      Rec* rec = irgen_record_new(scope->len);
      for (I32 j = 0; j < scope->len; j++) {
        Str* str = scope->list[j];
        Sym* sym = hash_map_get(*scope, str);
        irgen.ast_loc = sym->ast->loc;
        rec->names[j] = str;
        rec->irs[j]   = irgen_push_unary(Ir_Kind_typeof_load, sym->ir);
        hash_map_put_i32(&rec->position_from_name, str, j);
      }
      irgen.ast_loc = saved;

      Ir* ir = irgen_push_group(rec);
      Var* var = source->ir_var->var;
           var->blocks = irgen_fun_temp_end();
           var->declared_ir = ir;
           var->kind = Var_Kind_declared;
    }
  }

  irgen_ast(ast);
  irgen_fun_leave();
  // irgen_scope_leave();
  // del(irgen.scope_stack);

  irgen.fatal_ready = false;
  arena_free(temp);
  arena_free(irgen.temp_block_arena);
  arena_free(irgen.temp_var_arena);
  arena_free(irgen.temp_ir_arena);
  return irgen.funs;
}

void _test_ir(Cstr source_data, Cstr expected, Cstr file_name, I32 line) {
  Sources   sources = sources_init(16, 256);
  Str_View  source_sv = str_view_from_cstr(source_data);
  Source*   source  = sources_add_str_view(&sources, source_sv);
  Tokens    tokens  = lex_source(source, &sources.diags);
  Ast*   ast   = parse_tokens(&sources, tokens);
  Arena* arena = arena_init(KB(1) * sources.ast_count);

  Fun_Pool funs = irgen_ast_root(sources, arena, ast);
  {
    Cstr result = cstr_from_funs(arena, funs);
    test_at_source(result, expected, file_name, line, source_data);
  }
  if (diags_has_errors(&sources.diags)) {
    fputs(diag_render_all(arena, &sources.diags, false), stdout);
    assert(0);
  }
  arena_free(arena);
  str_free();
  arena_free(source->arena);
  sources_free(&sources);
}

#define test(source, expected) _test_ir(source, expected, __FILE__, __LINE__)

void irgen_test(void) {
  // test("equal : (a: F32; b: F32) -> B8\n epsilon:F32 = 0.00001\n result := a+epsilon >= b && a-epsilon <= b\n return result", "");
  // test("a:I32; for i : 0..a do i + 2", "");
  // test("a:I32; for i : 0..a do i + 2", "");
  // test("foo: import \"test2\"; bar: import \"test2\"; foo.hi; bar.hi", "");
  // test("foo:(a:I32) -> a do 1+2", "");
  // test("foo:(a:0..1) -> I32\n return a+2; foo(1)", "");
  // test("c: #type a \\ b; a:#type 3; b:#type 4", "");
  // test("p: @(x:8); p@.0",     "(bits 32)");
  // test("putchar: #foreign.c \"putchar\" type (char:I32) -> I32", "");
  // test("a: 1,2;", "");
  // test("a: I32 = 3; a+a", "");
  // test("a: 32'bits (0\\1) = 0", "");
  // test("a: I32 = 0; if 1 do { a = 1 }; a+a", "");
  // test("1", "");
  // test("a:[2]I32; a[0] = 1; a[0] + 2", "");
  // test("if 1 do 2 else 3", "");
  // test("foo : () -> ()", "");
  // test("foo : (a:I32) -> a+2; foo(1)", "");
  // test("putchar: #c putchar (char:I32) -> I32; a:(x:66; y:I32); putchar(a.x)", "");
  // test("b:a; a: 2", "");
  // test("a:1; a = 1", "");
  // test("a:(x:I32; y:I32); a.x", "");
  // test("A: (val:1; next:@B); B: (val:2; next:@A)", "");
  // test("A: (val:1; next:@B); B: (val:2; next:@A); a: A; b: B; a.next = @b; a.next@.val", "");
  // test("a:I32; a=0; while a != 10 do {a = a+ 1}", "");
  // test("foo:(a:I32; b:I32) -> a+b; foo(1)", "");
  // test("foo:(a:I32) -> { re; 1+2 }; foo(1)", "");
  // test("if 1\\2 do 3 else 4;", "");
  // test("foo:(a:I32) -> { if 1 return 2 else return 3 }; foo(2)", "");
  // test("a : (x:1)", "");
  // test("foo:() -> bar(); bar:()->foo()", "");
  // test("foo:#c foo () -> I32; foo()", "");
  // test("a = 1; if 1 do a+a", "");
}

#undef test
