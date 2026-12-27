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
  I32         offset;
  B8          global;
  Type**      block_types;
  Relations** block_relations;
  Fun*        current_fun;
  Cells*      cells;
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
  union Ir_Data {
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
  union Block_Data {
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

typedef struct Void_Pair Void_Pair;
struct Void_Pair { void* one; void* two; };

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
  Type_Kind_var,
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
  union Type_Data {
    U64       value;
    Type*     type;
    Pointer*  pointer;
    Var*      var;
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
  Arena*  temp_arena;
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
  struct Sem_Builtin {
    Type* len;
  } builtin;

  I32 sccid;
  Blocks* scc_stack;
  Fun* current_fun;

  Ir* current_ir;
  Loc current_loc;
  Block* current_block;

};
Sem sem = {};

void sem_fail(void) {
  if (sem.fatal_ready) {
    longjmp(sem.fatal, 1);
  }
  assert(0);
}

Diag* sem_diag_impl(Diag_Code code, Loc loc, Cstr compiler_file, I32 compiler_line) {
  return diag_error_impl(sem.diags, code, loc, compiler_file, compiler_line);
}

void sem_error_name_impl(Diag_Code code, Loc loc, Str* name, Cstr compiler_file, I32 compiler_line) {
  Diag* diag = sem_diag_impl(code, loc, compiler_file, compiler_line);
  if (diag) diag->data.name = name;
  sem_fail();
}

void sem_error_text_impl(Diag_Code code, Loc loc, Cstr text, Cstr compiler_file, I32 compiler_line) {
  Diag* diag = sem_diag_impl(code, loc, compiler_file, compiler_line);
  if (diag) diag->data.text = text;
  sem_fail();
}

void sem_error_simple_impl(Diag_Code code, Loc loc,
                             Cstr compiler_file, I32 compiler_line) {
  sem_diag_impl(code, loc, compiler_file, compiler_line);
  sem_fail();
}

Loc sem_loc(Ir* ir) {
  return ir->loc;
}

void sem_error_name_type_impl(Diag_Code code, Loc loc, Str* name, Type* type, Cstr compiler_file, I32 compiler_line) {
  Diag* diag = sem_diag_impl(code, loc, compiler_file, compiler_line);
  if (diag) {
    diag->data.missing.name = name;
    diag->data.missing.type = type;
  }
  sem_fail();
}

void sem_error_types_impl(Diag_Code code, Loc loc, Type* expected, Type* found, Cstr compiler_file, I32 compiler_line) {
  Diag* diag = sem_diag_impl(code, loc, compiler_file, compiler_line);
  if (diag) {
    diag->data.types.expected = expected;
    diag->data.types.found    = found;
  }
  sem_fail();
}

void sem_error_type_impl(Diag_Code code, Loc loc, Type* type, Cstr compiler_file, I32 compiler_line) {
  Diag* diag = sem_diag_impl(code, loc, compiler_file, compiler_line);
  diag->data.type = type;
  sem_fail();
}

void sem_error_operand_impl(Loc loc, Cstr op, Type* type,
                            Cstr compiler_file, I32 compiler_line) {
  Diag* diag = sem_diag_impl(Diag_Code_invalid_operand, loc,
                             compiler_file, compiler_line);
  if (diag) {
    diag->data.operand.op   = op;
    diag->data.operand.type = type;
  }
  sem_fail();
}

void sem_error_type_mismatch_impl(Loc loc, Type* expected, Type* found, Cstr compiler_file, I32 compiler_line) {
  sem_error_types_impl(Diag_Code_type_mismatch, loc, expected, found, compiler_file, compiler_line);
}

void sem_error_call_mismatch_impl(Loc loc, Type* expected, Type* found, Cstr compiler_file, I32 compiler_line) {
  sem_error_types_impl(Diag_Code_call_argument_mismatch, loc, expected, found, compiler_file, compiler_line);
}

#define sem_diag(code, loc) \
  sem_diag_impl((code), (loc), __FILE__, __LINE__)
#define sem_error_name(code, loc, name) \
  sem_error_name_impl((code), (loc), (name), __FILE__, __LINE__)
#define sem_error_name_type(code, loc, name, type) \
  sem_error_name_type_impl((code), (loc), (name), (type), __FILE__, __LINE__)
#define sem_error_text(code, loc, text) \
  sem_error_text_impl((code), (loc), (text), __FILE__, __LINE__)
#define sem_error_types(code, loc, expected, found) \
  sem_error_types_impl((code), (loc), (expected), (found), __FILE__, __LINE__)
#define sem_error_type(code, loc, type) \
  sem_error_type_impl((code), (loc), (type), __FILE__, __LINE__)
#define sem_error_operand(loc, op, type) \
  sem_error_operand_impl((loc), (op), (type), __FILE__, __LINE__)
#define sem_error_type_mismatch(loc, expected, found) \
  sem_error_type_mismatch_impl((loc), (expected), (found), __FILE__, __LINE__)
#define sem_error_call_mismatch(loc, expected, found) \
  sem_error_call_mismatch_impl((loc), (expected), (found), __FILE__, __LINE__)
#define sem_error_binary_operand(ir, op) \
  sem_error_binary_operand_impl((ir), (op), __FILE__, __LINE__)
#define sem_error_unary_operand(ir, op) \
  sem_error_unary_operand_impl((ir), (op), __FILE__, __LINE__)
#define sem_error_text(code, loc, text) \
  sem_error_text_impl((code), (loc), (text), __FILE__, __LINE__)
#define sem_error_simple(code, loc) \
  sem_error_simple_impl((code), (loc), __FILE__, __LINE__)

Ir_Field sem_record_get_by_position(Rec* record, I32 position) {
  Ir_Field field = {};
  field.name     = record->names[position];
  field.pos = position;
  field.ir = record->irs[position];
  return field;
}

Ir_Field sem_record_get_by_name(Rec* record, Str* name) {
  I32 position = hash_map_get_i32(record->position_from_name, name);
  Ir_Field field = sem_record_get_by_position(record, position);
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
  else if (ir == sem.irid_len) {
    string_builder_push_cstr(sb, "len");
  }
  else if (ir == sem.irid_none) {
    string_builder_push_cstr(sb, "none");
  }
  else if (ir == sem.irid_bits) {
    string_builder_push_cstr(sb, "bits");
  }
  else if (ir == sem.irid_type) {
    string_builder_push_cstr(sb, "type");
  }
  else if (ir == sem.irid_foreign) {
    string_builder_push_cstr(sb, "foreign");
  }
  else if (ir == sem.irid_float) {
    string_builder_push_cstr(sb, "float");
  }
  else {
    string_builder_push_cstr(sb, "r");
    I32 irid = ir - sem.irs.base;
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
  if (fun->name != sem.str_nil) {
    string_builder_push_str(sb, fun->name);
  }
  else {
    I32 fun_offset = fun - sem.funs.base;
    string_builder_push_i64(sb, fun_offset);
  }
}

void string_builder_push_blockid(String_Builder* sb, Block* block) {
  string_builder_push_cstr(sb, "b");
  I32 blockid = block - sem.blocks.base;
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
      Ir_Field field = sem_record_get_by_position(ir->rec, i);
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
      Ir_Field field = sem_record_get_by_position(ir->rec, i);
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
      Ir_Field field = sem_record_get_by_position(ir->rec, i);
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
    Fun* fun = &sem.funs.base[f];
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

void sem_print(void) {
  assert(0);
}

Blocks* sem_blocks_perm(Blocks* temp_list) {
  I32 size = sizeof(Blocks) + temp_list->length * sizeof(Block*);
  Blocks* perm_list = arena_push(sem.perm_arena, size);
  memcpy(perm_list, temp_list, size);
  arena_release_mark(sem.temp_block_arena, temp_list);
  return perm_list;
}

Vars* sem_vars_perm(Vars* temp_list) {
  I32 size = sizeof(Vars) + temp_list->length * sizeof(Var*);
  Vars* perm_list = arena_push(sem.perm_arena, size);
  memcpy(perm_list, temp_list, size);
  arena_release_mark(sem.temp_var_arena, temp_list);
  return perm_list;
}

Irs* sem_irs_perm(Irs* temp_list) {
  I32 size = sizeof(Irs) + temp_list->length * sizeof(Ir*);
  Irs* perm_list = arena_push(sem.perm_arena, size);
  memcpy(perm_list, temp_list, size);
  arena_release_mark(sem.temp_ir_arena, temp_list);
  return perm_list;
}

Fun* sem_fun_top(void) {
  Fun* fun = top(sem.fun_stack);
  return fun;
}

Var* sem_var_new(void) {
  Fun* fun = sem_fun_top();
  Var* var = &new(sem.vars);
  var->cell = arena_push_zero_type(sem.perm_arena, Cell, 1);
  var->cell->global = fun->global;
  fa_extend(sem.temp_var_arena, fun->vars, var);
  return var;
}

Block* sem_block_top(void) {
  Fun* fun = sem_fun_top();
  Block* block = fun->blocks->base[fun->blocks->length-1];
  return block;
}

Ir* sem_push(Ir ir) {
  Block* block = sem_block_top();
  Ir* new_ir = &new(sem.irs);
  *new_ir = ir;
  new_ir->loc = sem.ast_loc;
  fa_extend(sem.temp_ir_arena, block->irs, new_ir);
  return new_ir;
}

Ir* sem_pop(void) {
  Block* block = sem_block_top();
  Ir* new_ir = &pop(sem.irs);
  fa_del(block->irs);
  return new_ir;
}

Ir* sem_push_none(void) {
  Ir ir = { .kind = Ir_Kind_none };
  return sem_push(ir);
}

Ir* sem_push_macro_par(void) {
  Ir ir = { .kind = Ir_Kind_macro_par };
  return sem_push(ir);
}

Ir* sem_push_type(Ir* of) {
  Ir ir = { .kind = Ir_Kind_type, .unary = of };
  return sem_push(ir);
}

Ir* sem_push_int(I64 i64) {
  Ir ir = { .kind = Ir_Kind_int, .i64 = i64 };
  return sem_push(ir);
}

Ir* sem_push_float(F64 f64) {
  Ir ir = { .kind = Ir_Kind_float, .f64 = f64 };
  return sem_push(ir);
}

Ir* sem_push_arg(Var* var) {
  Ir ir = { .kind = Ir_Kind_arg, .var = var};
  return sem_push(ir);
}

Ir* sem_push_str(Str* str) {
  Ir ir = { .kind = Ir_Kind_str, .str = str };
  return sem_push(ir);
}

Ir* sem_push_var(Var* var) {
  var->loc = sem.ast_loc;
  Ir ir = { .kind = Ir_Kind_var, .var = var };
  return sem_push(ir);
}

Ir* sem_push_fun(Fun* fun) {
  Ir ir = { .kind = Ir_Kind_fun, .fun = fun };
  return sem_push(ir);
}

Ir* sem_push_maybe_using(Str* str, Use* uses) {
  Ir ir = { .kind = Ir_Kind_maybe_using, .maybe_using = { .name = str, .uses = uses } };
  return sem_push(ir);
}

Use* sem_use(Ir* base) {
  Use* use = arena_push_zero(sem.perm_arena, sizeof(Use));
       use->base  = base;
       use->depth = sem.scope_stack.length;
       use->loc   = base->loc;
       use->next  = sem.uses;
  sem.uses = use;
  return use;
}

Ir* sem_push_import(Source* source) {
  Ir ir = { .kind = Ir_Kind_import, .source = source };
  return sem_push(ir);
}

Ir* sem_push_unary(Ir_Kind kind, Ir* one) {
  Ir ir = { .kind = kind, .unary = one };
  return sem_push(ir);
}

Ir* sem_push_load(Ir* one) {
  Fun* fun = sem_fun_top();
  Ir ir = { .kind = Ir_Kind_load, .unary = one };
  if (fun->kind == Fun_Kind_temp) {
    ir.kind = Ir_Kind_typeof_load;
  }
  return sem_push(ir);
}

Ir* sem_push_binary(Ir_Kind kind, Ir* one, Ir* two) {
  Ir ir = { .kind = kind, .binary = { .one = one, .two = two } };
  return sem_push(ir);
}

Ir* sem_push_record(Rec* rec) {
  Ir ir = { .kind = Ir_Kind_record, .rec = rec };
  return sem_push(ir);
}

Ir* sem_push_group(Rec* rec) {
  Ir ir = { .kind = Ir_Kind_group, .rec = rec };
  return sem_push(ir);
}

Ir* sem_push_meet(Rec* rec) {
  Ir ir = { .kind = Ir_Kind_meet, .rec = rec };
  return sem_push(ir);
}

Ir* sem_push_position_offset(Ir* record, I32 position) {
  Ir ir = { .kind = Ir_Kind_position_offset, .position = { .of = record, .at = position } };
  return sem_push(ir);
}

Ir* sem_push_name_offset(Ir* record,Str* name) {
  Ir ir = { .kind = Ir_Kind_name_offset, .name_offset = { .of = record, .at = name } };
  return sem_push(ir);
}

Rec* sem_record_new(I32 length) {
  Rec* new_record = &new(sem.records);
  new_record->length = length;
  new_record->names  = arena_push_zero(sem.perm_arena, length*sizeof(Str*));
  new_record->irs    = arena_push_zero(sem.perm_arena, length*sizeof(Ir*));
  new_record->position_from_name = hash_map_init(sem.perm_arena, length);
  return new_record;
}

Block* sem_block_branch(Ir* cond) {
  Block* block = sem_block_top();
  block->branch.cond = cond;
  block->kind = Block_Kind_branch;
  return block;
}

Block* sem_block_jump(void) {
  Block* block = sem_block_top();
  block->kind = Block_Kind_jump;
  return block;
}

void sem_block_link_jump_to_block(Jump* jump, Block* block) {
  jump->to_block = block;
  block->preds.length++;
}

Block* sem_block_leave(void) {
  Block* block = sem_block_top();
  block->irs = sem_irs_perm(block->irs);
  // NOTE: per each ir only one cast is allowed
  fa_init(sem.perm_arena, block->sem_irs, block->irs->length*2);
  return block;
}

Block* sem_block_new(void) {
  sem_block_leave();
  Fun* fun = sem_fun_top();
  Block* block = &new(sem.blocks);
  memset(block, 0, sizeof(Block));
  block->id = fun->blocks->length;
  fa_extend(sem.temp_block_arena, fun->blocks, block);
  fa_temp(sem.temp_ir_arena, block->irs);
  return block;
}

Block* sem_block_return(void) {
  Fun* fun = sem_fun_top();
  Block* block = sem_block_top();
  block->kind = Block_Kind_jump;
  sem_block_link_jump_to_block(&block->jump, fun->ret_block);
  sem_block_new();
  return block;
}

Ir* sem_ast(Ast* ast);

void sem_sym_put(Str* str, Sym* sym) {
  Hash_Map* scope = top(sem.scope_stack);
  hash_map_put(scope, str, sym);
}

Sym* sem_sym_get(Str* str) {
  for (I32 i = sem.scope_stack.length - 1; i >= 0; i--) {
    Hash_Map* scope = sem.scope_stack.base[i];
    Sym* sym = hash_map_get(*scope, str);
    if (sym) {
      return sym;
    }
  }
  return 0;
}

Fun* sem_fun_temp(void) {
  Fun* fun = &new(sem.funs_temp);
  fun->kind = Fun_Kind_temp;
  add(sem.fun_stack, fun);
  fun->name = 0;
  {
    Block* block = &new(sem.blocks);
    memset(block, 0, sizeof(Block));
    fa_temp(sem.temp_ir_arena, block->irs);
    fa_temp(sem.temp_var_arena, fun->vars);
    fa_temp(sem.temp_block_arena, fun->blocks);
    fa_extend(sem.temp_block_arena, fun->blocks, block);
  }
  return fun;
}

Blocks* sem_fun_temp_end() {
  Fun* fun = top(sem.fun_stack);
  sem_block_leave();
  Blocks* blocks = sem_blocks_perm(fun->blocks);
  for (I32 i = 0; i < fun->vars->length; i++) {
    Var* temp_var = fun->vars->base[i];
    temp_var->cell = arena_push_zero_type(sem.perm_arena, Cell, 1);
    temp_var->cell->block_types = arena_push_zero(sem.perm_arena, blocks->length * sizeof(Type*));
  }

  del(sem.fun_stack);
  del(sem.funs_temp);
  return blocks;
}

void sem_var_declare(Var* var, Ast* node) {
  sem_fun_temp();
  Ir* ir = sem_ast(node);
  if (ir->kind == Ir_Kind_fun) {
    ir->fun->name = var->name;
  }
  var->blocks = sem_fun_temp_end();
  var->declared_ir = ir;
  var->kind = Var_Kind_declared;
}

Hash_Map* sem_record_enter(Ast_List* list) {
  Hash_Map* scope = hash_map_new(sem.perm_arena, list->length);
  for (I32 i = 0; i < list->length; i++) {
    Ast* ast = list->base[i];
    if (ast->kind == Ast_Kind_declare) {
      Str* str = str_from_loc(ast->declare.lhs);
      Sym* sym = &new(sem.syms);
      sym->loc = ast->declare.lhs;
      sym->ast = ast->declare.rhs;
      sym->kind = Sym_Kind_field;
      hash_map_put(scope, str, sym);
    }
    else if (ast->kind == Ast_Kind_use) {
      sem_error_text(Diag_Code_unsupported_construct, sem.ast_loc, "use inside record");
    }
  }
  add(sem.scope_stack, scope);
  return scope;
}

void sem_scope_enter(Ast* ast) {
  assert(ast->kind == Ast_Kind_scope);
  Ast_List* uses = ast->scope.uses;
  Ast_Decls* decls = ast->scope.decls;

  for (I32 i = 0; i < uses->length; i++) {
    Ast* use  = uses->base[i];
    Ir*  base = sem_ast(use);
    sem_use(base);
  }

  Hash_Map* scope = hash_map_new(sem.perm_arena, decls->length);
  for (I32 i = 0; i < decls->length; i++) {
    Ast_Decl decl = decls->base[i];
    Str* str = str_from_loc(decl.lhs);
    Sym* sym = &new(sem.syms);
    sym->loc = decl.lhs;
    sym->ast = decl.rhs;
    hash_map_put(scope, str, sym);
    Sym* previous = sem_sym_get(str);
    if (previous) {
      Diag* diag = sem_diag(Diag_Code_shadowed_declaration, sym->loc);
      if (diag) {
        diag->data.name = str;
        I32 parent = (I32)(diag - sem.diags->base);
        Diag* note = diag_note(sem.diags, parent, Diag_Code_previous_declaration, previous->loc);
        if (note) note->data.name = str;
      }
      sem_fail();
    }
    if (sym->ast->kind == Ast_Kind_import) {
      // TODO: alias names for var
      sym->kind = Sym_Kind_variable;
      sym->ir = sym->ast->source->ir_var;
    }
    else {
      Var* var = sem_var_new();
      var->kind = Var_Kind_declared;
      var->state = Var_State_unresolved;
      var->name = str;

      sym->kind = Sym_Kind_variable;
      sym->ir = sem_push_var(var);
    }
  }
  add(sem.scope_stack, scope);

  for (I32 i = 0; i < scope->len; i++) {
    Str* key = scope->list[i];
    Sym* sym = hash_map_get(*scope, key);
    if (sym->ast->kind != Ast_Kind_import) {
      sem_var_declare(sym->ir->var, sym->ast);
    }
  }
}

Hash_Map* sem_scope_leave(void) {
  Hash_Map* scope = pop(sem.scope_stack);
  while (sem.uses && sem.uses->depth > sem.scope_stack.length) {
    sem.uses = sem.uses->next;
  }
  return scope;
}

Fun* sem_fun_enter(void) {
  Fun* fun = &new(sem.funs);
  fun->ret_block = &new(sem.blocks);
  memset(fun->ret_block, 0, sizeof(Block));
  fa_temp(sem.temp_ir_arena, fun->ret_block->irs);
  add(sem.fun_stack, fun);
  {
    Block* block = &new(sem.blocks);
    memset(block, 0, sizeof(Block));
    fa_temp(sem.temp_ir_arena, block->irs);
    fa_temp(sem.temp_var_arena, fun->vars);
    fa_temp(sem.temp_block_arena, fun->blocks);
    fa_extend(sem.temp_block_arena, fun->blocks, block);
  }
  Var* ret_var = sem_var_new();
  fun->ret_ir = sem_push_var(ret_var);
  fun->ret_ir->var->name = str_from_cstr("__ret");
  return fun;
}

Fun* sem_fun_leave(void) {
  Fun* fun = top(sem.fun_stack);
  Block* block = sem_block_top();
  block->kind = Block_Kind_jump;
  sem_block_link_jump_to_block(&block->jump, fun->ret_block);
  sem_block_leave();
  fun->ret_block->id = fun->blocks->length;
  fa_extend(sem.temp_block_arena, fun->blocks, fun->ret_block);
   // NOTE: it is not needed to generate load for return variable
  // fa_temp(sem.temp_ir_arena, fun->ret_block->irs);
  // fun->ret_load = sem_push_unary(Ir_Kind_load, fun->ret_ir);
  fun->ret_block->irs = sem_irs_perm(fun->ret_block->irs);
  fa_init(sem.perm_arena, fun->ret_block->sem_irs, fun->ret_block->irs->length*2);
  fun->blocks = sem_blocks_perm(fun->blocks);
  fun->vars = sem_vars_perm(fun->vars);
  sem.block_length_max = max(sem.block_length_max, fun->blocks->length);
  del(sem.fun_stack);
  return fun;
}

void sem_builtin_enter(void) {
  // foreign : (c: (str:Str) -> (fun: @Type) -> @Fun)
  // len : (record: @Type) -> I32
  add(sem.scope_stack, &sem.builtins);
}

void sem_builtin_leave(void) {
  sem_scope_leave();
}

void sem_assign(Ast* lhs, Ir* rhs) {
  switch (lhs->kind) {
  case Ast_Kind_name: {
    Str* str = str_from_loc(lhs->loc);
    Sym* sym = sem_sym_get(str);
    if (sym) {
      if (sym->kind == Sym_Kind_variable) {
        sem_push_binary(Ir_Kind_store, sym->ir, rhs);
      }
      else if (sym->kind == Sym_Kind_parameter) {
        sem_push_binary(Ir_Kind_store, sym->ir, rhs);
      }
      else {
        sem_error_name(Diag_Code_not_assignable, lhs->loc, str);
      }
    }
    else if (sem.uses) {
      Ir* var = sem_push_maybe_using(str, sem.uses);
      sem_push_binary(Ir_Kind_store, var, rhs);
    }
    else {
      sem_error_name(Diag_Code_undefined_name, lhs->loc, str);
    }
  } break;
  case Ast_Kind_declare: {
    Str* str = str_from_loc(lhs->declare.lhs);
    Sym* sym = sem_sym_get(str);
    if (sym) {
      Diag* diag = sem_diag(Diag_Code_shadowed_declaration, lhs->loc);
      if (diag) {
        diag->data.name = str;
        I32 parent = (I32)(diag - sem.diags->base);
        Diag* note = diag_note(sem.diags, parent, Diag_Code_previous_declaration, sym->loc);
        if (note) note->data.name = str;
      }
      sem_fail();
    }
    else {
      Var* var = sem_var_new();
      var->name = str;
      sym = arena_push_zero(sem.perm_arena, sizeof(Sym));
      sym->kind = Sym_Kind_variable;
      sym->ast = 0;
      sym->loc = lhs->loc;
      sym->ir = sem_push_var(var);
      sem_var_declare(var, lhs->declare.rhs);
      sem_sym_put(var->name, sym);
      sem_push_binary(Ir_Kind_store, sym->ir, rhs);
    }
  } break;
  case Ast_Kind_record: {
    if (rhs->kind == Ir_Kind_load || rhs->kind == Ir_Kind_typeof_load) {
      rhs = rhs->unary;
    }
    for (I32 i = 0; i < lhs->list->length; i++) {
      Ir* offset = sem_push_position_offset(rhs, i);
      Ir* at = sem_push_unary(Ir_Kind_load, offset);
      Ast* ast = lhs->list->base[i];
      sem_assign(ast, at);
    }
  } break;
  case Ast_Kind_meet: {
    sem_error_simple(Diag_Code_invalid_assignment_target, lhs->loc);
  } break;
  default : {
    Ir* lhs_ir = sem_ast(lhs);
    if (lhs_ir->kind == Ir_Kind_load || lhs_ir->kind == Ir_Kind_typeof_load) {
      lhs_ir->kind = Ir_Kind_store;
      lhs_ir->binary.two = rhs;
    }
    else {
      sem_error_simple(Diag_Code_invalid_assignment_target, lhs->loc);
    }
  } break;
  }
}

Type* sem_declare_resolve(Var* var);
Field type_record_get_by_name(Record* record, Str* name);
Field type_record_get_by_position(Record* record, I32 pos);
Type* type_of_cell(Block* block, Cell* cell, Type* declared);
Type* type_of_ir(Ir* ir);
Type* type_join(Type* one, Type* two);
Type* type_meet(Type* one, Type* two);
Type* type_size_defined(I32 bits_size, Type* bits_of);
B8 scalar_is_single(Scalar* scalar);
I64 scalar_min(Scalar* scalar);
Type* type_int(I64 i64);
Scalar* sem_scalar_merge(Scalar* one, Scalar* two);
Scalar* sem_scalar_meet(Scalar* one, Scalar* two);
Scalar* sem_scalar_float_widen(Scalar* scalar);
Scalar* sem_scalar_int_to_float(Scalar* scalar, I16 bits_size, I16 bits_man);
B8 type_is_float(Type* type);
Type* type_float_cast(Type* from, Type* to);

void string_builder_push_scalar(String_Builder* sb, Scalar* scalar) {
  if (scalar->length > 1) {
    string_builder_push_cstr(sb, "(");
  }
  for (I32 i = 0; i < scalar->length; i++ ) {
    I64 one = scalar->pairs[i].lo;
    I64 two = scalar->pairs[i].hi;
    if (one == two) {
      string_builder_push_i64(sb, one);
    }
    else {
      string_builder_push_i64(sb, one);
      string_builder_push_cstr(sb, "..");
      string_builder_push_i64(sb, two);
    }
    if (i+1 < scalar->length) {
      string_builder_push_cstr(sb, "\\");
    }
  }
  if (scalar->length > 1) {
    string_builder_push_cstr(sb, ")");
  }
}

void string_builder_push_type(String_Builder* sb, Type* type) {
  if (!type) return;
  string_builder_push_i64(sb, type->bits_size);
  if (has_flag(type->flag, Type_Flag_size_defined)) {
    string_builder_push_cstr(sb, "'");
  }
  else {
    string_builder_push_cstr(sb, " ");
  }
  if (type->kind == Type_Kind_scalar && type->scalar->kind == Scalar_Kind_float) {
    string_builder_push_cstr(sb, "float ");
  }
  else {
    string_builder_push_cstr(sb, "bits ");
  }
  switch (type->kind) {
  case Type_Kind_none:
    string_builder_push_cstr(sb, "none");
  break;
  case Type_Kind_var:
    string_builder_push_cstr(sb, "var");
  break;
  case Type_Kind_undefined:
    string_builder_push_cstr(sb, "undef");
  break;
  case Type_Kind_type:
    string_builder_push_cstr(sb, "type ");
    string_builder_push_type(sb, type->type);
  break;
  case Type_Kind_fun: {
    string_builder_push_type(sb, type->function->arg);
    string_builder_push_cstr(sb, " -> ");
    string_builder_push_type(sb, type->function->ret);
  } break;
  case Type_Kind_scalar: {
    if (type->scalar->kind == Scalar_Kind_float) {
      string_builder_push_cstr(sb, "f");
      string_builder_push_i64(sb, type->scalar->bits_exp);
      string_builder_push_cstr(sb, ";");
      string_builder_push_i64(sb, type->scalar->bits_man);
      string_builder_push_cstr(sb, " ");
    }
    string_builder_push_scalar(sb, type->scalar);
  } break;
  case Type_Kind_ptr: {
    // Type* declared = type->pointer->declared;
    string_builder_push_cstr(sb, "@");
    // string_builder_push_type(sb, block, declared);

    if (type->pointer->set.len) {
      string_builder_push_cstr(sb, "|");
      Hash_Set stack = type->pointer->set;
      for (I32 i = 0; i < stack.len; i++) {
        // Cell* cell = stack.list[i];
        // TODO:
        // string_builder_push_var(sb, var);
        if (i+1 < stack.len) {
          string_builder_push_cstr(sb, "\\");
        }
      }
      string_builder_push_cstr(sb, "|");
    }
  } break;
  case Type_Kind_record: {
    Record* record = type->record;
    string_builder_push_cstr(sb, "record");
    string_builder_push_cstr(sb, "(");
    for (I32 pos = 0; pos < record->length; pos++) {
      Field field = {};
      field.name = record->names[pos];
      field.type = record->types[pos];

      if (field.name) {
        string_builder_push_str(sb, field.name);
        string_builder_push_cstr(sb, "'");
        string_builder_push_i64(sb, field.offset);
        string_builder_push_cstr(sb, ":");
        string_builder_push_type(sb, field.type);
      }
      else {
        string_builder_push_type(sb, field.type);
      }
      if (pos+1 < record->length) {
        string_builder_push_cstr(sb, ", ");
      }
    }
    string_builder_push_cstr(sb, ")");
  } break;
  case Type_Kind_span: {
    string_builder_push_cstr(sb, "[");
    string_builder_push_type(sb, type->span->length);
    string_builder_push_cstr(sb, "]");
    string_builder_push_cstr(sb, "(");
    string_builder_push_type(sb, type->span->of_type);
    string_builder_push_cstr(sb, ")");
  } break;
  case Type_Kind_array: {
    string_builder_push_cstr(sb, "[");
    string_builder_push_i64(sb, type->array->length);
    string_builder_push_cstr(sb, "]");
    string_builder_push_cstr(sb, "(");
    string_builder_push_type(sb, type->array->of_type);
    string_builder_push_cstr(sb, ")");
    // I32 length = type->array->length;
    // string_builder_push_cstr(sb, "(");
    // for (I32 i = 0; i < length; i++) {
    //   Type* item = type->array->types[i];
    //   string_builder_push_type(sb, block, item);
    //   if (i+1 < length) {
    //     string_builder_push_cstr(sb, ", ");
    //   }
    // }
    // string_builder_push_cstr(sb, ")");
  } break;
  case Type_Kind_join_records: {
    Join* join = type->join;
    string_builder_push_cstr(sb, "join ");
    string_builder_push_cstr(sb, "(");
    for (I32 i = 0; i < join->records.len; i++) {
      Type* element = join->records.list[i];
      string_builder_push_type(sb, element);
      if (i+1 < join->records.len) {
        string_builder_push_cstr(sb, " \\ ");
      }
    }
    string_builder_push_cstr(sb, ")");
  } break;
  }
}

Str_View str_view_from_sem(Arena* arena, Fun_Pool funs) {
  String_Builder sb = string_builder_begin(arena);
  for (I32 f = 0; f < funs.length; f++) {
    Fun* fun = &sem.funs.base[f];
    string_builder_push_fun(&sb, fun);
    if (fun->kind == Fun_Kind_macro) {
      string_builder_push_cstr(&sb, " #macro ");
      continue;
    }
    string_builder_push_cstr(&sb, " : ");
    string_builder_push_type(&sb, fun->type);
    string_builder_push_cstr(&sb, " {");

    for (I32 b = 0; b < fun->blocks->length; b++) {
      Block* block = fun->blocks->base[b];
      string_builder_push_cstr(&sb, "\n  ");
      string_builder_push_blockid(&sb, block);
      string_builder_push_cstr(&sb, ":");

      string_builder_push_i64(&sb, block->sccid);

      string_builder_push_cstr(&sb, "$");
      string_builder_push_i64(&sb, block->state);

      string_builder_push_cstr(&sb, "|");
      for (I32 i = 0; i < block->preds.length; i++) {
        Block* pred = block->preds.base[i];
        string_builder_push_blockid(&sb, pred);
        string_builder_push_cstr(&sb, ",");
      }
      string_builder_push_cstr(&sb, "|");

      for (I32 i = 0; i < block->sem_irs->length; i++) {
        Ir* ir = block->sem_irs->base[i];
        string_builder_push_cstr(&sb, "\n");
        string_builder_push_indent(&sb, 2);
        string_builder_push_ir(&sb, ir);
        string_builder_push_cstr(&sb, " : ");
        Type* type = type_of_ir(ir);
        string_builder_push_type(&sb, type);
      }
      switch (block->kind) {
      case Block_Kind_none:
      break;
      case Block_Kind_jump:
        string_builder_push_cstr(&sb, "\n");
        string_builder_push_indent(&sb, 2);
        string_builder_push_cstr(&sb, "jump ");
        string_builder_push_blockid(&sb, block->jump.to_block);
      break;
      case Block_Kind_branch:
        string_builder_push_cstr(&sb, "\n");
        string_builder_push_indent(&sb, 2);
        string_builder_push_cstr(&sb, "if ");
        string_builder_push_irid(&sb, block->branch.cond);
        string_builder_push_cstr(&sb, " then ");
        string_builder_push_blockid(&sb, block->branch.nez.to_block);
        string_builder_push_cstr(&sb, " else ");
        string_builder_push_blockid(&sb, block->branch.eqz.to_block);
      break;
      }
    }
    string_builder_push_cstr(&sb, "\n");
    string_builder_push_indent(&sb, 2);
    string_builder_push_cstr(&sb, "ret");
    string_builder_push_cstr(&sb, "\n}\n");

    for (I32 i = 0; i < fun->vars->length; i++) {
      Var* var = fun->vars->base[i];
      string_builder_push_var(&sb, var);
      string_builder_push_cstr(&sb, " = { ");
      for (I32 b = 0; b < fun->blocks->length; b++) {
        Block* block = fun->blocks->base[b];
        if (var->cell->block_types) {
          Type* type     = var->cell->block_types[block->id];
          if (type) {
            string_builder_push_blockid(&sb, block);
            string_builder_push_cstr(&sb, ": ");
            string_builder_push_type(&sb, type);
            if (b + 1 < fun->blocks->length) {
              string_builder_push_cstr(&sb, ", ");
            }
          }
        }
      }
      string_builder_push_cstr(&sb, "}\n");
    }
  }
  Str_View result = string_builder_end(&sb);
  return result;
}

Cstr cstr_from_sem(Arena* arena, Fun_Pool funs) {
  Cstr result = str_view_from_sem(arena, funs).base;
  return result;
}

Cstr cstr_from_type(Type* type) {
  String_Builder sb = string_builder_begin(sem.perm_arena);
  string_builder_push_type(&sb, type);
  Cstr result = string_builder_end(&sb).base;
  return result;
}

I64 scalar_max(Scalar* scalar) {
  return scalar->pairs[scalar->length-1].hi;
}

I64 scalar_min(Scalar* scalar) {
  return scalar->pairs[0].lo;
}

B8 scalar_is_single(Scalar* scalar) {
  I64 min = scalar_min(scalar);
  I64 max = scalar_max(scalar);
  return min == max;
}

Range scalar_limits(Scalar* scalar) {
  Range range = { .lo = scalar_min(scalar), .hi = scalar_max(scalar) };
  return range;
}

B8 scalar_have(Scalar* scalar, I64 i64) {
  for (I32 i = 0; i < scalar->length; i++) {
    Range pair = scalar->pairs[i];
    if (pair.lo <= i64 && i64 <= pair.hi) {
      return true;
    }
  }
  return false;
}

Scalar* sem_scalar_init(I32 max_len) {
  Scalar* result = arena_push(sem.perm_arena, sizeof(Scalar) + max_len * sizeof(Range));
  result->length = 0;
  return result;
}

Scalar* scalar_reflow(Range range, I16 bits) {
  Scalar* result = sem_scalar_init(2);
  I64 lo_converted = bits_convert(range.lo, bits);
  I64 hi_converted = bits_convert(range.hi, bits);
  if (lo_converted == range.lo && hi_converted == range.hi) {
    result->length = 1;
    result->pairs[0] = range;
  }
  else if ((lo_converted < range.lo && hi_converted == range.hi && range.hi < lo_converted-1)
       ||  (hi_converted > range.hi && lo_converted == range.lo && range.lo > hi_converted+1)) {
    // -128..118 \ 120..127
    result->length = 2;
    result->pairs[0].lo = bits_min(bits);
    result->pairs[0].hi = hi_converted;
    result->pairs[1].lo = lo_converted;
    result->pairs[1].hi = bits_max(bits);
  }
  else {
    // -128..127 or -128..119 \ 120..127
    result->length = 1;
    result->pairs[0].lo = bits_min(bits);
    result->pairs[0].hi = bits_max(bits);
  }
  return result;
}

B8 scalar_is_subrange(Scalar* one, Scalar* two) {
  // x in two => x in one
  // necessary: |one| < |two|
  I32 o = 0; I32 t = 0;
  while (o < one->length && t < two->length) {
    if (one->pairs[o].lo < two->pairs[t].lo) {
      // 0..
      //   2..
      return false;
    }
    else if (one->pairs[o].lo > two->pairs[t].hi) {
      //      2..
      // 0..1 ...
      t++;
    }
    else if (one->pairs[o].hi <= two->pairs[t].hi) {
      //   2..4
      // 0.....5
      o++;
    }
    else {
      return false;
    }
  }
  return o == one->length;
}

B8 pointer_is_single_cell(Pointer* ptr) {
  return ptr->set.len == 1;
}

typedef struct Subtype_Visited Subtype_Visited;
struct Subtype_Visited {
  I32   length;
  Void_Pair* base;
};

B8 subtype_visited_contains(Subtype_Visited* v, void* one, void* two) {
  for (I32 i = 0; i < v->length; i++) {
    if (v->base[i].one == one && v->base[i].two == two) return true;
  }
  return false;
}

void subtype_visited_push(Subtype_Visited* v, void* one, void* two) {
  arena_extend(sem.temp_arena, v->base, (v->length + 1) * sizeof(Void_Pair));
  v->base[v->length].one = one;
  v->base[v->length].two = two;
  v->length++;
}

B8 type_is_same_rec(Type* one, Type* two, Subtype_Visited* visited) {
  B8 result = false;
  if (one->kind != two->kind) {
    result = false;
  }
  else {
    switch (one->kind) {
    case Type_Kind_none: {
      result = true;
    } break;
    case Type_Kind_var: {
      result = one->var == two->var;
    } break;
    case Type_Kind_undefined: {
      result = false;
    } break;
    case Type_Kind_type: {
      result = true;
    } break;
    case Type_Kind_scalar: {
      B8 size_equal = one->bits_size == two->bits_size && one->bits_align == two->bits_align;
      B8 scalar_equal = one->scalar->bits_exp == two->scalar->bits_exp
                     && one->scalar->bits_man == two->scalar->bits_man
                     && one->scalar->kind     == two->scalar->kind;
      result = size_equal && scalar_equal;
    } break;
    case Type_Kind_record: {
      if (one->record->length != two->record->length) {
        result = false;
      }
      else {
        result = true;
        for (I32 i = 0; i < one->record->length; i++) {
          Field field_one = type_record_get_by_position(one->record, i);
          Field field_two;
          if (field_one.name) {
            field_two = type_record_get_by_name(two->record, field_one.name);
            if (field_two.pos < 0) {
              result = false;
              break;
            }
          }
          else {
            field_two = type_record_get_by_position(two->record, i);
          }
          if (!type_is_same_rec(field_one.type, field_two.type, visited)) {
            result = false;
            break;
          }
        }
      }
    } break;
    case Type_Kind_ptr: {
      if (subtype_visited_contains(visited, one->pointer, two->pointer)) {
        result = true;
      }
      else {
        subtype_visited_push(visited, one->pointer, two->pointer);
        // TODO: need to check whether pointer is global/stack/
        result = true;
        if (two->pointer->set.len > 0) {
          for (I32 i = 0; i < one->pointer->set.len; i++) {
            Cell* cell = one->pointer->set.list[i];
            if (!hash_set_exists(&two->pointer->set, cell)) {
              result = false;
            }
          }
        }
        Type* one_declared = one->pointer->declared;
        Type* two_declared = two->pointer->declared;
        if (one_declared && two_declared) {
          if (!type_is_same_rec(one_declared, two_declared, visited)) {
            result = false;
          }
        }
      }
    } break;
    case Type_Kind_fun: {
      result = false;
    } break;
    case Type_Kind_array: {
      if (one->array->length == two->array->length) {
        result = type_is_same_rec(one->array->of_type, two->array->of_type, visited);
      }
      else {
        result = false;
      }
    } break;
    case Type_Kind_span: {
      if (type_is_same_rec(one->span->length, two->span->length, visited)) {
        result = type_is_same_rec(one->span->of_type, two->span->of_type, visited);
      }
      else {
        result = false;
      }
    } break;
    case Type_Kind_join_records: {
      if (one->join->records.len == two->join->records.len) {
        result = true;
        for (I32 i = 0; i < one->join->records.len; i++) {
          Type* element = one->join->records.list[i];
          B8 is_exists = hash_set_exists(&two->join->records, element);
          if (!is_exists) {
            result = false;
            break;
          }
        }
      }
      else {
        result = false;
      }
    } break;
    }
  }
  return result;
}

B8 type_is_same(Type* one, Type* two) {
  Subtype_Visited visited = {0};
  visited.base = arena_push(sem.temp_arena, sizeof(Void_Pair));
  B8 result = type_is_same_rec(one, two, &visited);
  arena_release_mark(sem.temp_arena, visited.base);
  return result;
}

B8 type_is_subtype_rec(Type* one, Type* two, Subtype_Visited* visited) {
  //    one is subtype of two
  // (1..3) is subtype of 1 -- false
  // (1..2) is subtype of (1..3) -- true
  B8 result = false;
  if (one->kind == two->kind) {
    switch (one->kind) {
    case Type_Kind_none: {
      result = true;
    } break;
    case Type_Kind_var: {
      result = one->var == two->var;
    } break;
    case Type_Kind_undefined: {
      result = false;
    } break;
    case Type_Kind_type: {
      result = true;
    } break;
    case Type_Kind_scalar: {
      if (one->scalar->kind == two->scalar->kind) {
        result = scalar_is_subrange(one->scalar, two->scalar);
      }
      else if (one->scalar->kind == Scalar_Kind_int && !has_flag(one->flag, Type_Flag_size_defined)) {
        result = true;
      }
    } break;
    case Type_Kind_ptr: {
      if (subtype_visited_contains(visited, one->pointer, two->pointer)) {
        result = true;
      }
      else {
        result = true;
        subtype_visited_push(visited, one->pointer, two->pointer);
        // TODO: need to check whether pointer is global/stack/
        if (two->pointer->set.len > 0) {
          for (I32 i = 0; i < one->pointer->set.len; i++) {
            Cell* cell = one->pointer->set.list[i];
            if (!hash_set_exists(&two->pointer->set, cell)) {
              result = false;
            }
          }
        }
        Type* one_declared = one->pointer->declared;
        Type* two_declared = two->pointer->declared;
        if (one_declared && two_declared) {
          if (!type_is_subtype_rec(one_declared, two_declared, visited)) {
            result = false;
          }
        }
      }
    } break;
    case Type_Kind_record: {
      result = true;
      if (one->record->length > two->record->length) {
        result = false;
      }
      for (I32 i = 0; i < one->record->length; i++) {
        Field field_one = type_record_get_by_position(one->record, i);
        Field field_two;
        if (field_one.name) {
          field_two = type_record_get_by_name(two->record, field_one.name);
          if (field_two.pos < 0) {
            result = false;
            break;
          }
        }
        else {
          if (i >= two->record->length) {
            result = false;
            break;
          }
          field_two = type_record_get_by_position(two->record, i);
        }
        if (!type_is_subtype_rec(field_one.type, field_two.type, visited)) {
          result = false;
        }
      }
    } break;
    case Type_Kind_array: {
      // TODO: should [2]I8 be subtype of [4]I8?
      if (one->array->length == two->array->length) {
        // NOTE: [2]I8 is not subtype of [2]I16
        result = type_is_same_rec(one->array->of_type, two->array->of_type, visited);
      }
      else {
        result = false;
      }
    } break;
    case Type_Kind_span: {
      if (type_is_subtype_rec(one->span->length, two->span->length, visited)) {
        // NOTE: []I8 is not subtype of []I16
        result = type_is_same_rec(one->span->of_type, two->span->of_type, visited);
      }
      else {
        result = false;
      }
    } break;
    case Type_Kind_fun: {
      result = false;
    } break;
    case Type_Kind_join_records: {
      if (one->join->records.len <= two->join->records.len) {
        result = true;
        for (I32 i = 0; i < one->join->records.len; i++) {
          Type* element = one->join->records.list[i];
          B8 is_exists = hash_set_exists(&two->join->records, element);
          if (!is_exists) {
            result = false;
            break;
          }
        }
      }
      else {
        result = false;
      }
    } break;
    }
  }
  else if (one->kind == Type_Kind_array && two->kind == Type_Kind_span) {
    Type* type_length_one = type_int(one->array->length);
    if (type_is_subtype_rec(type_length_one, two->span->length, visited)) {
      result = type_is_same_rec(one->array->of_type, two->span->of_type, visited);
    }
    else {
      result = false;
    }
  }
  else if (one->kind == Type_Kind_ptr && two->kind == Type_Kind_var) {
    if (subtype_visited_contains(visited, one->pointer, two->var)) {
      result = true;
    }
    else {
      subtype_visited_push(visited, one->pointer, two->var);
      if (one->pointer->set.len > 0) {
        result = hash_set_exists(&one->pointer->set, two->var->cell);
      }
      else {
        result = true;
      }
      Type* one_declared = one->pointer->declared;
      Type* two_declared = sem_declare_resolve(two->var);
      if (one_declared && two_declared) {
        if (!type_is_subtype_rec(one_declared, two_declared, visited)) {
          result = false;
        }
      }
    }
  }
  else if (one->kind == Type_Kind_var && two->kind == Type_Kind_ptr) {
    if (subtype_visited_contains(visited, one->var, two->pointer)) {
      result = true;
    }
    else {
      subtype_visited_push(visited, one->var, two->pointer);
      if (one->pointer->set.len > 0) {
        result = hash_set_exists(&two->pointer->set, one->var->cell);
      }
      else {
        result = true;
      }
      Type* one_declared = sem_declare_resolve(one->var);
      Type* two_declared = two->pointer->declared;
      if (one_declared && two_declared) {
        if (!type_is_subtype_rec(one_declared, two_declared, visited)) {
          result = false;
        }
      }
    }
  }
  else {
    result = false;
  }

  return result;
}

B8 type_is_false(Type* type) {
  B8 result = false;
  switch (type->kind) {
  case Type_Kind_scalar: {
    if (type->scalar->kind == Scalar_Kind_float) {
      result = -1 <= scalar_min(type->scalar) && scalar_max(type->scalar) <= 0;
    }
    else if (scalar_is_single(type->scalar)) {
      I64 val = scalar_min(type->scalar);
      result = val == 0;
    }
    else {
      result = false;
    }
  } break;
  default: result = false;
  }
  return result;
}

B8 type_is_true(Type* type) {
  B8 result = false;
  switch (type->kind) {
  case Type_Kind_scalar: {
    if (type->scalar->kind == Scalar_Kind_float) {
      result = !scalar_have(type->scalar, -1) && !scalar_have(type->scalar, 0);
    }
    else {
      result = !scalar_have(type->scalar, 0);
    }
  } break;
  default: result = false;
  }
  return result;
}

Type* sem_element_of_join(Ir* ir) {
  I32 irid = ir - sem.irs.base;
  return sem.elements[irid];
}

void sem_element_of_join_put(Ir* ir, Type* element) {
  I32 irid = ir - sem.irs.base;
  sem.elements[irid] = element;
}

B8 type_is_const(Type* type) {
  B8 result = false;
  switch (type->kind) {
  case Type_Kind_none: {
    result = true;
  } break;
  case Type_Kind_var: {
    result = false;
  } break;
  case Type_Kind_undefined: {
    result = false;
  } break;
  case Type_Kind_type: {
    result = true;
  } break;
  case Type_Kind_scalar: {
    result = scalar_is_single(type->scalar);
  } break;
  case Type_Kind_record: {
    result = true;
    for (I32 i = 0; i < type->record->length; i++) {
      Type* field_declared = type->record->types[i];
      if (!type_is_const(field_declared)) {
        result = false;
        break;
      }
    }
  } break;
  case Type_Kind_array: {
    result = type_is_const(type->array->of_type);
  } break;
  case Type_Kind_span: {
    // TODO: what is const?
    result = type_is_const(type->array->of_type);
  } break;
  case Type_Kind_ptr: {
    result = pointer_is_single_cell(type->pointer);
  } break;
  case Type_Kind_fun: {
    result = true; // TODO: consider when is false
  } break;
  case Type_Kind_join_records: {
    result = false; // TODO: consider when is false
  } break;
  }
  return result;
}

B8 type_is_subtype(Block* block, Type* one, Type* two) {
  Subtype_Visited visited = {0};
  visited.base = arena_push(sem.temp_arena, sizeof(Void_Pair));
  B8 result = type_is_subtype_rec(one, two, &visited);
  arena_release_mark(sem.temp_arena, visited.base);
  return result;
}

Type* type_of_ir(Ir* ir) {
  I32 irid = ir - sem.irs.base;
  Type* type = sem.type_of_irs[irid];
  return type;
}

void type_of_ir_put(Ir* ir, Type* type) {
  I32 irid = ir - sem.irs.base;
  sem.type_of_irs[irid] = type;
}

Type* type_in_set(Type* type) {
  Type* result = sem.type_none;
  I32 i = hash_mix(type->value, type->bits_size);
  i = hash_mix(i, type->kind);
  i = hash_mix(i, type->bits_align);
  i = hash_mix(i, type->flag);
  for (;;) {
    i &= sem.type_set.cap - 1;
    Type* key = sem.type_set.keys[i];
    if (!key) {
      sem.type_set.keys[i] = type;
      result = type;
      break;
    }
    else {
      if (key->kind == type->kind
      &&  key->value == type->value
      &&  key->bits_size == type->bits_size
      &&  key->bits_align == type->bits_align
      &&  key->flag == type->flag) {
        del(sem.types);
        result = key;
        break;
      }
    }
    i++;
  }
  return result;
}

B8 sem_scalar_is_equal(Scalar* one, Scalar* two) {
  B8 result = one->kind == two->kind
           && one->bits_exp == two->bits_exp
           && one->bits_man == two->bits_man;

  if (result) {
    if (one->length == two->length) {
      result = true;
      for (I32 i = 0; i < one->length; i++) {
        if (one->pairs[i].lo != two->pairs[i].lo) {
          result = false;
          break;
        }
        else if (one->pairs[i].hi != two->pairs[i].hi) {
          result = false;
          break;
        }
      }
    }
    else {
      result = false;
    }
  }
  return result;
}

Type* type_type(Type* type) {
  Type* result = sem.type_none;
  I32 i = 0;
  for (;;) {
    i &= sem.type_type_set.cap - 1;
    Type* key = sem.type_type_set.keys[i];
    if (!key) {
      sem.type_type_set.keys[i] = type;
      break;
    }
    else {
      if (key == type) {
        type = key;
        break;
      }
    }
    i++;
  }
  Type* new_type = &new(sem.types);
  new_type->kind = Type_Kind_type;
  new_type->bits_align = 0;
  new_type->bits_size  = 0;
  new_type->flag = Type_Flag_comptime_const;
  new_type->type = type;
  result = type_in_set(new_type);
  return result;
}

Record* type_record_init(I32 length) {
  Record* result = arena_push(sem.perm_arena, sizeof(Record));
  result->length  = length;
  result->names   = arena_push_zero(sem.perm_arena, length * sizeof(Str*));
  result->types   = arena_push(sem.perm_arena, length * sizeof(Type*));
  result->offsets = arena_push(sem.perm_arena, length * sizeof(I32));
  result->position_from_name   = hash_map_init(sem.perm_arena, length);
  return result;
}

U64 sem_record_hash(Record* record) {
  return 0;
}

B8 type_record_is_equal(Record* one, Record* two) {
  B8 result = false;
  if (one->length == two->length) {
    result = true;
    for (I32 i = 0; i < one->length; i++) {
      if (one->names[i] != two->names[i]) {
        result = false;
        break;
      }
      else if (one->types[i] != two->types[i]) {
        result = false;
        break;
      }
    }
  }
  return result;
}

Type* type_record(Record* record) {
  Type* result = sem.type_none;
  if (record->length > 0) {
    for (I32 i = sem_record_hash(record); ; i++) {
      i &= sem.record_set.cap - 1;
      Record* key_record = sem.record_set.keys[i];
      if (!key_record) {
        sem.record_set.keys[i] = record;
        break;
      }
      else {
        if (type_record_is_equal(key_record, record)) {
          arena_release_mark(sem.perm_arena, record);
          record = key_record;
          break;
        }
      }
    }

    I16 bits_align = 0;
    I16 bits_size = 0;
    for (I32 j = 0; j < record->length; j++) {
      Type* field_type = record->types[j];
      if (field_type->bits_size != 0) {
        bits_align = max(bits_align, field_type->bits_align);
        bits_size = align_up(bits_size, field_type->bits_align);
        record->offsets[j] = bits_size;
        bits_size += field_type->bits_size;
      }
      else {
        record->offsets[j] = -1;
      }
      bits_size = align_up(bits_size, bits_align);
    }

    Type* type = &new(sem.types);
    type->kind = Type_Kind_record;
    type->flag = 0;
    type->bits_size  = bits_size;
    type->bits_align = bits_align;
    type->record = record;
    result = type_in_set(type);
  }
  else {
    result = sem.type_none;
  }
  return result;
}

Type* type_join_records(Join* join) {
  Type* result = sem.type_none;
  if (join->records.len > 0) {
    I32 i = 0;
    for (;;) {
      i &= sem.join_set.cap - 1;
      Join* key = sem.join_set.keys[i];
      if (!key) {
        sem.join_set.keys[i] = join;
        break;
      }
      else {
        if (hash_set_is_equal(key->records, join->records)) {
          arena_release_mark(sem.perm_arena, join);
          join = key;
          break;
        }
      }
      i++;
    }

    I16 bits_align = 0;
    I16 bits_size = 0;

    for (I32 e = 0; e < join->records.len; e++) {
      Type* element = join->records.list[e];
      bits_size  = max(bits_size,  element->bits_size);
      bits_align = max(bits_align, element->bits_align);
    }

    Type* new_type = &new(sem.types);
    new_type->kind = Type_Kind_join_records;
    new_type->bits_align = bits_align;
    new_type->bits_size  = bits_size;
    new_type->flag = 0;
    new_type->join = join;
    result = type_in_set(new_type);
  }
  return result;
}

Scalar* sem_scalar_intern(Scalar* scalar) {
  I32 i = 0;
  for (;;) {
    i &= sem.scalar_set.cap - 1;
    Scalar* key = sem.scalar_set.keys[i];
    if (!key) {
      sem.scalar_set.keys[i] = scalar;
      break;
    }
    else {
      if (sem_scalar_is_equal(key, scalar)) {
        arena_release_mark(sem.perm_arena, scalar);
        scalar = key;
        break;
      }
    }
    i++;
  }
  return scalar;
}

Type* type_int_scalar(Scalar* scalar) {
  Type* result = sem.type_none;
  if (scalar->length == 0) {
    result = sem.type_none;
  }
  else {
    scalar->kind     = Scalar_Kind_int;
    scalar->bits_exp = 0;
    scalar->bits_man = 0;
    scalar = sem_scalar_intern(scalar);
    I64 min = scalar_min(scalar);
    I64 max = scalar_max(scalar);
    I16 bits_size = bits_needed(min, max);
    Type* new_type = &new(sem.types);
    new_type->kind = Type_Kind_scalar;
    new_type->bits_align = align_up(bits_size, 8);
    new_type->bits_size  = bits_size;
    new_type->flag = 0;
    if (min == max) {
      new_type->flag = Type_Flag_comptime_const;
    }
    new_type->scalar = scalar;
    result = type_in_set(new_type);
  }

  return result;
}

Type* type_range(I64 min, I64 max) {
  Scalar* scalar = sem_scalar_init(1);
  scalar->length = 1;
  scalar->pairs[0].lo = min;
  scalar->pairs[0].hi = max;
  return type_int_scalar(scalar);
}

Type* type_float_scalar(I16 bits_exp, I16 bits_man, Scalar* scalar) {
  if (scalar->length == 0) {
    return sem.type_none;
  }
  scalar->kind = Scalar_Kind_float;
  scalar->bits_exp = bits_exp;
  scalar->bits_man = bits_man;
  I16 bits_size = bits_exp + bits_man + 1;
  scalar = sem_scalar_intern(scalar);
  Type* new_type = &new(sem.types);
        new_type->kind = Type_Kind_scalar;
        new_type->bits_align = bits_size;
        new_type->bits_size  = bits_size;
        new_type->flag = Type_Flag_size_defined;
        new_type->scalar = scalar;
  I64 min = scalar_min(scalar);
  I64 max = scalar_max(scalar);
  if (min == max) {
    new_type->flag |= Type_Flag_comptime_const;
  }

  return type_in_set(new_type);
}

Type* type_float_full(I16 bits_exp, I16 bits_man) {
  I16 bits_size = bits_exp + bits_man + 1;
  Scalar* scalar = sem_scalar_init(1);
  scalar->length = 1;
  if (bits_size == 32) {
    scalar->pairs[0].lo = I32_MIN;
    scalar->pairs[0].hi = I32_MAX;
  }
  else {
    scalar->pairs[0].lo = I64_MIN;
    scalar->pairs[0].hi = I64_MAX;
  }
  return type_float_scalar(bits_exp, bits_man, scalar);
}

B8 type_is_float(Type* type) {
  return type->scalar->kind == Scalar_Kind_float;
}

B8 type_is_int(Type* type) {
  return type->scalar->kind == Scalar_Kind_int;
}

Scalar* sem_scalar_float_widen(Scalar* scalar) {
  Scalar* result = sem_scalar_init(scalar->length);
  result->length = scalar->length;
  for (I32 i = 0; i < scalar->length; i++) {
    F32 lo = float_f32_of_key(scalar->pairs[i].lo);
    F32 hi = float_f32_of_key(scalar->pairs[i].hi);
    I64 lo_key = isnan(lo) ? (signbit(lo) ? I64_MIN : I64_MAX) : float_key_of_f64((F64)lo);
    I64 hi_key = isnan(hi) ? (signbit(hi) ? I64_MIN : I64_MAX) : float_key_of_f64((F64)hi);
    assert(lo_key <= hi_key);
    result->pairs[i].lo = lo_key;
    result->pairs[i].hi = hi_key;
  }
  return result;
}

Scalar* sem_scalar_int_to_float(Scalar* scalar, I16 bits_size, I16 bits_man) {
  I64 limit = ((I64)1) << (bits_man + 1);
  Scalar* result = sem_scalar_init(scalar->length);
  result->length = scalar->length;
  for (I32 i = 0; i < scalar->length; i++) {
    I64 lo = scalar->pairs[i].lo;
    I64 hi = scalar->pairs[i].hi;
    assert(-limit <= lo && lo <= limit);
    assert(-limit <= hi && hi <= limit);
    if (bits_size == 32) {
      result->pairs[i].lo = float_key_of_f32((F32)lo);
      result->pairs[i].hi = float_key_of_f32((F32)hi);
    }
    else {
      result->pairs[i].lo = float_key_of_f64((F64)lo);
      result->pairs[i].hi = float_key_of_f64((F64)hi);
    }
    assert(result->pairs[i].lo <= result->pairs[i].hi);
  }
  return result;
}

B8 type_float_is_same(Scalar* one, Scalar* two) {
  B8 result = one->bits_exp == two->bits_exp
           && one->bits_man == two->bits_man;
  return result;
}

Type* type_float_meet(Type* one, Type* two) {
  Type* result = sem.type_none;
  if (type_float_is_same(one->scalar, two->scalar)) {
    return type_float_scalar(one->scalar->bits_exp, one->scalar->bits_man, sem_scalar_meet(one->scalar, two->scalar));
  }
  else if (one->scalar->bits_exp == F32_EXP && two->scalar->bits_exp == F64_EXP) {
    result = type_float_scalar(F64_EXP, F64_MAN, sem_scalar_meet(sem_scalar_float_widen(one->scalar), two->scalar));
  }
  else if (one->scalar->bits_exp == F64_EXP && two->scalar->bits_exp == F32_EXP) {
    result = type_float_scalar(F64_EXP, F64_MAN, sem_scalar_meet(one->scalar, sem_scalar_float_widen(two->scalar)));
  }
  return result;
}

Type* type_float_join(Type* one, Type* two) {
  Scalar* scalar;
  if (type_float_is_same(one->scalar, two->scalar)) {
    scalar = sem_scalar_merge(one->scalar, two->scalar);
    return type_float_scalar(one->scalar->bits_exp, one->scalar->bits_man, scalar);
  }
  if (one->scalar->bits_exp == F32_EXP) {
    scalar = sem_scalar_merge(sem_scalar_float_widen(one->scalar), two->scalar);
  }
  else if (two->scalar->bits_exp == F32_EXP) {
    scalar = sem_scalar_merge(one->scalar, sem_scalar_float_widen(two->scalar));
  }
  else {
    sem_error_type_mismatch(sem.current_ir->loc, two, one);
  }
  return type_float_scalar(F64_EXP, F64_MAN, scalar);
}

Type* type_float_cast(Type* from, Type* to) {
  if (type_float_is_same(from->scalar, to->scalar)) {
    return type_float_scalar(to->scalar->bits_exp, to->scalar->bits_man, from->scalar);
  }
  if (from->scalar->bits_exp == F32_EXP && to->scalar->bits_exp == F64_EXP) {
    return type_float_scalar(F64_EXP, F64_MAN, sem_scalar_float_widen(from->scalar));
  }
  if (from->scalar->bits_exp == F64_EXP && to->scalar->bits_exp == F32_EXP) {
    Scalar* full = sem_scalar_init(1);
    full->length = 1;
    full->pairs[0].lo = I32_MIN;
    full->pairs[0].hi = I32_MAX;
    return type_float_scalar(F32_EXP, F32_MAN, full);
  }
  sem_error_type_mismatch(sem.current_ir->loc, to, from);
  return 0;
}

Type* type_function(Function* function) {
  Type* result = sem.type_none;
  I32 i = 0;
  for (;;) {
    i &= sem.scalar_set.cap - 1;
    Function* key = sem.function_set.keys[i];
    if (!key) {
      sem.function_set.keys[i] = function;
      break;
    }
    else {
      if (key->fun == function->fun
      && key->arg == function->arg
      && key->ret == function->ret
      && key->foreign_name == function->foreign_name
      && key->foreign_id == function->foreign_id) {
        arena_release_mark(sem.perm_arena, function);
        function = key;
        break;
      }
    }
    i++;
  }

  Type* new_type = &new(sem.types);
  new_type->kind = Type_Kind_fun;
  new_type->function = function;
  new_type->flag       = 0;
  new_type->bits_size  = 64;
  new_type->bits_align = 64;
  if (new_type->function->fun) {
    new_type->flag = Type_Flag_comptime_const;
  }

  result = type_in_set(new_type);
  return result;
}

Type* type_function_foreign(Function* function, Str* foreign_name) {
  Function* function_foreign = arena_push(sem.perm_arena, sizeof(Function));
  *function_foreign = *function;
  function_foreign->foreign_name = foreign_name;
  function_foreign->foreign_id = fa_push(sem.foreign_funs, function_foreign);
  return type_function(function_foreign);
}

Ir* sem_push_ir(Block* block, Ir sem_ir) {
  Ir* new_ir = &new(sem.irs);
  *new_ir = sem_ir;
  fa_add(block->sem_irs, new_ir);
  return new_ir;
}

Ir* sem_push_int_extend(Block* block, Ir* value, I16 bits) {
  Ir sem_ir = { Ir_Kind_int_cast, .int_cast = { .value=value, .bits = bits } };
  Ir* new_ir = sem_push_ir(block, sem_ir);
  Type* value_type = type_of_ir(value);
  Type* type = &new(sem.types);
  *type = *value_type;
  type->bits_size = bits;
  type->bits_align = align_up(bits, 8);
  type = type_in_set(type);
  type_of_ir_put(new_ir, type);
  return new_ir;
}

Ir* sem_push_float_cast(Block* block, Ir* value, Type* type) {
  Ir sem_ir = { Ir_Kind_float_cast, .int_cast = { .value=value, .bits=type->bits_size } };
  Ir* new_ir = sem_push_ir(block, sem_ir);
  type_of_ir_put(new_ir, type);
  return new_ir;
}

Ir* sem_push_float_from_int_cast(Block* block, Ir* value, Type* type) {
  Ir sem_ir = { Ir_Kind_float_from_int_cast, .cast_value = value };
  Ir* new_ir = sem_push_ir(block, sem_ir);
  type_of_ir_put(new_ir, type);
  return new_ir;
}

Ir* sem_push_int_from_float_cast(Block* block, Ir* value, Type* type) {
  Ir sem_ir = { Ir_Kind_int_from_float_cast, .cast_value = value };
  Ir* new_ir = sem_push_ir(block, sem_ir);
  type_of_ir_put(new_ir, type);
  return new_ir;
}

Ir* sem_push_record_cast(Block* block, Ir* value, Type* type) {
  Ir sem_ir = { Ir_Kind_record_cast, .cast_value = value };
  Ir* new_ir = sem_push_ir(block, sem_ir);
  type_of_ir_put(new_ir, type);
  return new_ir;
}

Ir* sem_push_array_cast(Block* block, Ir* value, Type* type) {
  Ir sem_ir = { Ir_Kind_array_cast, .cast_value = value };
  Ir* new_ir = sem_push_ir(block, sem_ir);
  type_of_ir_put(new_ir, type);
  return new_ir;
}

Type_Pair type_of_ir_binary(Ir* ir) {
  Type* one = type_of_ir(ir->binary.one);
  Type* two = type_of_ir(ir->binary.two);
  Type_Pair result = { one, two };
  return result;
}

void sem_error_binary_operand_impl(Ir* ir, Cstr op, Cstr compiler_file, I32 compiler_line) {
  Type_Pair types = type_of_ir_binary(ir);
  Type* bad = types.one;
  if (bad && bad->kind == Type_Kind_scalar) bad = types.two;
  sem_error_operand_impl(ir->loc, op, bad, compiler_file, compiler_line);
}

void sem_error_unary_operand_impl(Ir* ir, Cstr op, Cstr compiler_file, I32 compiler_line) {
  sem_error_operand_impl(ir->loc, op, type_of_ir(ir->unary), compiler_file, compiler_line);
}

Type* type_of_ir_unary(Ir* ir) {
  Type* result = type_of_ir(ir->unary);
  return result;
}

Type* type_size_defined(I32 bits_size, Type* bits_of) {
  Type* type = &new(sem.types);
       *type = *bits_of;
        type->flag |= Type_Flag_size_defined;
        type->bits_size = bits_size;
  return type_in_set(type);
}

Type* sem_scalar_reflow_binary(Block* block, Ir* ir, Range range, Type_Pair types) {
  Type* result = sem.type_none;
  I16 bits_size = bits_needed(range.lo, range.hi);
  I16 res_bits_size = max(types.one->bits_size, types.two->bits_size);
  if (has_flag(types.one->flag, Type_Flag_size_defined) || has_flag(types.two->flag, Type_Flag_size_defined)) {
    if (!has_flag(types.two->flag, Type_Flag_size_defined)) {
      if (types.one->bits_size >= types.two->bits_size) {
        ir->binary.two = sem_push_int_extend(block, ir->binary.two, types.one->bits_size);
      }
      else {
        assert(0);
      }
    }
    else if (!has_flag(types.one->flag, Type_Flag_size_defined)) {
      if (types.two->bits_size >= types.one->bits_size) {
        ir->binary.one = sem_push_int_extend(block, ir->binary.one, types.two->bits_size);
      }
      else {
        assert(0);
      }
    }
    else {
      if (types.two->bits_size > types.one->bits_size) {
        ir->binary.one = sem_push_int_extend(block, ir->binary.one, types.two->bits_size);
      }
      if (types.one->bits_size > types.two->bits_size) {
        ir->binary.two = sem_push_int_extend(block, ir->binary.two, types.one->bits_size);
      }
    }
    Scalar* scalar = scalar_reflow(range, res_bits_size);
    Type* unsized = type_int_scalar(scalar);
    result = type_size_defined(res_bits_size, unsized);
  }
  else {
    if (types.two->bits_size > types.one->bits_size) {
      ir->binary.one = sem_push_int_extend(block, ir->binary.one, types.two->bits_size);
    }
    if (types.one->bits_size > types.two->bits_size) {
      ir->binary.two = sem_push_int_extend(block, ir->binary.two, types.one->bits_size);
    }
    types = type_of_ir_binary(ir);
    if (bits_size > types.one->bits_size) {
      ir->binary.one = sem_push_int_extend(block, ir->binary.one, bits_size);
    }
    if (bits_size > types.two->bits_size) {
      ir->binary.two = sem_push_int_extend(block, ir->binary.two, bits_size);
    }
    result = type_range(range.lo, range.hi);
  }
  return result;
}

F64 sem_float_of_key(I64 key, I16 bits_exp) {
  return bits_exp == 8 ? (F64)float_f32_of_key(key) : float_f64_of_key(key);
}

I64 sem_float_key_of_lo(F64 value, I16 bits_exp) {
  if (bits_exp == 8) {
    F32 v = (F32)value;
    if (isfinite(v)) v = nextafterf(v, -INFINITY);
    return float_key_of_f32(v);
  }
  F64 v = value;
  if (isfinite(v)) v = nextafter(v, -INFINITY);
  return float_key_of_f64(v);
}

I64 sem_float_key_of_hi(F64 value, I16 bits_exp) {
  if (bits_exp == 8) {
    F32 v = (F32)value;
    if (isfinite(v)) v = nextafterf(v, INFINITY);
    return float_key_of_f32(v);
  }
  F64 v = value;
  if (isfinite(v)) v = nextafter(v, INFINITY);
  return float_key_of_f64(v);
}

Type* type_int(I64 i64) {
  return type_range(i64, i64);
}

Type* type_float(F64 f64) {
  Scalar* scalar = sem_scalar_init(1);
  scalar->length = 1;
  I64 key = float_key_of_f32((F32)f64);
  scalar->pairs[0].lo = key;
  scalar->pairs[0].hi = key;
  return type_float_scalar(F32_EXP, F32_MAN, scalar);
}

Type* type_scalar_offset(Scalar* scalar, I64 offset) {
  Scalar* new_scalar = sem_scalar_init(scalar->length);
  new_scalar->length = scalar->length;
  for (I32 i = 0; i < scalar->length; i++) {
    Range offset_pair = { .lo = scalar->pairs[i].lo + offset, .hi = scalar->pairs[i].hi + offset };
    new_scalar->pairs[i] = offset_pair;
  }

  return type_int_scalar(scalar);
}

Scalar* sem_scalar_merge(Scalar* one, Scalar* two) {
  Scalar* new_ints = sem_scalar_init(one->length + two->length);
  I32 len_one = one->length;
  I32 len_two = two->length;
  I32 o = 0; I32 t = 0;
  Range start;
  if (one->pairs[o].lo < two->pairs[t].lo) start = one->pairs[o++];
  else start = two->pairs[t++];
  while (o < len_one && t < len_two) {
    Range next;
    if (one->pairs[o].lo < two->pairs[t].lo) next = one->pairs[o++];
    else next = two->pairs[t++];

    if (start.hi == I64_MAX || start.hi + 1 >= next.lo) {
      if (start.hi < next.hi) start.hi = next.hi;
    }
    else {
      new_ints->pairs[new_ints->length++] = start;
      start = next;
    }
  }
  if (o < len_one) {
    while (o < len_one && (start.hi == I64_MAX || start.hi + 1 >= one->pairs[o].lo)) {
      if (start.hi < one->pairs[o].hi) {
        start.hi = one->pairs[o].hi;
        o++;
        break;
      }
      o++;
    }
  }
  else {
    while (t < len_two && (start.hi == I64_MAX || start.hi + 1 >= two->pairs[t].lo)) {
      if (start.hi < two->pairs[t].hi) {
        start.hi = two->pairs[t].hi;
        t++;
        break;
      }
      t++;
    }
  }
  new_ints->pairs[new_ints->length++] = start;
  for (; o < len_one; o++) {
    new_ints->pairs[new_ints->length++] = one->pairs[o];
  }
  for (; t < len_two; t++) {
    new_ints->pairs[new_ints->length++] = two->pairs[t];
  }
  return new_ints;
}

Type* type_scalar_merge(Scalar* one, Scalar* two) {
  return type_int_scalar(sem_scalar_merge(one, two));
}

Field type_record_get_by_position(Record* record, I32 position) {
  Field field = {};
  field.name   = record->names[position];
  field.type   = record->types[position];
  field.offset = record->offsets[position];
  field.pos    = position;
  return field;
}

Field type_record_get_by_name(Record* record, Str* name) {
  I32 position = hash_map_get_i32(record->position_from_name, name);
  if (position < 0) {
    Field missing = {0};
    missing.name = name;
    missing.pos  = -1;
    return missing;
  }
  return type_record_get_by_position(record, position);
}

I32 type_record_bits_nopad(Record* record, I32 alignment) {
  Type* type_last   = record->types[record->length - 1];
  I32   offset_last = record->offsets[record->length - 1];
  I32   result      = align_up(offset_last + type_last->bits_size, alignment);
  return result;
}

Cell* sem_cell_find(Cells* cells, I32 offset) {
  for (I32 i = 0; i < cells->length; i++) {
    if (cells->base[i].offset == offset) {
      return &cells->base[i];
    }
  }
  return 0;
}

Cell* sem_cell_get_or_add(Cells* cells, I32 offset) {
  Cell* cell = sem_cell_find(cells, offset);
  if (cell) {
    return cell;
  }

  I32 i = cells->length;
  while (i > 0 && cells->base[i-1].offset > offset) {
    cells->base[i] = cells->base[i-1];
    i--;
  }
  cells->base[i].offset           = offset;
  cells->base[i].block_types      = 0;
  cells->base[i].block_relations  = 0;
  cells->length++;
  return &cells->base[i];
}

void sem_var_kind(Var* var) {
  if (var->kind != Var_Kind_none) {
    if (has_flag(var->declared->flag, Type_Flag_comptime_const)) {
      var->kind = Var_Kind_constant;
    }
    else {
      var->kind = Var_Kind_declared;
    }
  }
}

I64 sem_name_offset_combine(Str* name, I32 offset) {
  I64 strid  = name->id;
  assert(strid > 0);
  I64 result = strid << 32 | offset;
  return result;
}

void sem_record_declare_fields(Cell* cell, Type* type);
void sem_cell_not_assigned(Block* block, Cell* cell);
void sem_cell_relations_at_block_put(Block* block, Cell* cell, Relations relations);
Relations* sem_cell_relations_at_block(Block* block, Cell* cell);

Field sem_get_field_by_name(Block* block, Ir* ir, Cell* cell, Type* declared, Str* name) {
  Field result = { .offset = -1, .name = name };
  if (declared->kind == Type_Kind_record) {
    Record* record = declared->record;
    I32 pos = hash_map_get_i32(record->position_from_name, name);
    if (pos < 0) {
      sem_error_name(Diag_Code_unknown_field, sem.current_ir->loc, name);
    }
    result.offset = record->offsets[pos];
    result.pos    = pos;
    result.type   = record->types[pos];
    result.cell   = &cell->cells->base[pos];
  }
  else if (declared->kind == Type_Kind_join_records) {
    Type* type_cell = type_of_cell(block, cell, declared);
    Join* join = declared->join;
    if (type_cell->kind == Type_Kind_join_records) {
      join = type_cell->join;
    }
    Type* first_element   = 0;
    B8    is_size_defined = false;
    I32   bits_size       = -1;
    Relations relations = {};
              relations.base   = 0;
              relations.length = 0;
              relations.cell   = cell;
    if (type_cell->kind == Type_Kind_record) {
      relations.base = arena_push_type(sem.perm_arena, Relation, 1);
      first_element = type_cell;
      Record* record = type_cell->record;
      result.pos = hash_map_get_i32(record->position_from_name, name);
      if (result.pos < 0) {
        sem_error_name_type(Diag_Code_join_field_missing, sem.current_ir->loc, name, type_cell);
      }
      result.offset = record->offsets[result.pos];
      result.type   = record->types[result.pos];
      bits_size     = result.type->bits_size;
      is_size_defined |= has_flag(result.type->flag, Type_Flag_size_defined);
      Relation relation = { .lhs = record->types[result.pos], .rhs = type_cell };
      add(relations, relation);
    }
    else {
      relations.base = arena_push_type(sem.perm_arena, Relation, join->records.len);
      result.type = sem.type_none;
      for (I32 i = 0; i < join->records.len; i++) {
        Type* element = join->records.list[i];
        Record* record = element->record;
        result.pos = hash_map_get_i32(record->position_from_name, name);
        if (result.pos < 0) {
          sem_error_name_type(Diag_Code_join_field_missing, sem.current_ir->loc, name, element);
        }
        else if (result.offset < 0) {
          result.offset = record->offsets[result.pos];
          result.type   = record->types[result.pos];
          bits_size     = result.type->bits_size;
          first_element = element;
          is_size_defined |= has_flag(result.type->flag, Type_Flag_size_defined);
          Relation relation = { .lhs = record->types[result.pos], .rhs = element };
          add(relations, relation);
        }
        else if (result.offset != record->offsets[result.pos]) {
          sem_error_name(Diag_Code_join_field_mismatch, sem.current_ir->loc, name);
        }
        else if (bits_size != record->types[result.pos]->bits_size) {
          sem_error_name(Diag_Code_join_field_mismatch, sem.current_ir->loc, name);
        }
        else {
          result.type = type_join(result.type, record->types[result.pos]);
          is_size_defined |= has_flag(result.type->flag, Type_Flag_size_defined);
          Relation relation = { .lhs = record->types[result.pos], .rhs = element };
          add(relations, relation);
        }
      }
    }

    if (!first_element) {
      sem_error_name(Diag_Code_empty_narrowed_record, sem.current_ir->loc, name);
    }
    else {
      sem_element_of_join_put(ir, first_element);
      Cell* cell_field = sem_cell_find(cell->cells, result.offset);
      sem_cell_relations_at_block_put(block, cell_field, relations);
      if (is_size_defined) {
        result.type = type_size_defined(bits_size, result.type);
      }
      if (type_cell == sem.type_undef) {
        sem_cell_not_assigned(block, cell_field);
      }
      result.cell = cell_field;
    }
  }
  else if (declared->kind == Type_Kind_array) {
    if (name == sem.str_len) {
      result.offset = -8;
      result.cell = &cell->cells->base[0];
      result.type = sem.type_len;
      result.pos = 0;
    }
    else {
      sem_error_name(Diag_Code_unknown_field, sem.current_ir->loc, name);
    }
  }
  else if (declared->kind == Type_Kind_span) {
    if (name == sem.str_len) {
      result.offset = 0;
      result.cell = &cell->cells->base[0];
      result.type = sem.type_len;
      result.pos  = 0;
    }
    else {
      sem_error_name(Diag_Code_unknown_field, sem.current_ir->loc, name);
    }
  }
  else {
    sem_error_type(Diag_Code_invalid_field_base, sem.current_ir->loc, declared);
  }

  return result;
}

Array* type_array_init(I32 length) {
  Array* result = arena_push(sem.perm_arena, sizeof(Array) + length * sizeof(Type*));
  result->length = length;
  return result;
}

Type* type_array(Array* array) {
  Type* result;
  if (array->length != 0) {
    I32 i = 0;
    for (;;) {
      i &= sem.array_set.cap - 1;
      Array* key_array = sem.array_set.keys[i];
      if (!key_array) {
        sem.array_set.keys[i] = array;
        break;
      }
      else {
        if (key_array->length == array->length && key_array->of_type == array->of_type) {
          B8 is_equal = true;
          I32 length = key_array->length;
          for (I32 j = 0; j < length; j++) {
            Type* type = key_array->types[j];
            if (type != array->types[j]) {
              is_equal = false;
            }
          }
          if (is_equal) {
            arena_release_mark(sem.perm_arena, array);
            array = key_array;
            break;
          }
        }
      }
      i++;
    }

    Type* type = &new(sem.types);
    type->kind = Type_Kind_array;
    type->flag = 0;
    I32 length = array->length;
    type->bits_size  = array->of_type->bits_size  * length;
    type->bits_align = array->of_type->bits_align * length;
    type->array = array;
    result = type_in_set(type);
  }
  else {
    result = sem.type_none;
  }
  return result;
}

Type* type_span(Span* span) {
  Type* result;
  if (span->length != 0) {
    I32 i = 0;
    for (;;) {
      i &= sem.span_set.cap - 1;
      Span* key_span = sem.span_set.keys[i];
      if (!key_span) {
        sem.span_set.keys[i] = span;
        break;
      }
      else {
        if (key_span->length == span->length && key_span->of_type == span->of_type) {
          arena_release_mark(sem.perm_arena, span);
          span = key_span;
          break;
        }
      }
      i++;
    }

    Type* type = &new(sem.types);
    type->kind = Type_Kind_span;
    type->flag = 0;
    type->bits_size  = 64 + 64;
    type->bits_align = 64;
    type->span = span;
    result = type_in_set(type);
  }
  else {
    result = sem.type_none;
  }
  return result;
}

Type* type_pointer(Pointer* pointer);

Type* type_meet(Type* one, Type* two) {
  Type* result = sem.type_none;

  if (one->kind == Type_Kind_none) {
    result = two;
  }
  else if (two->kind == Type_Kind_none) {
    result = one;
  }
  else {
    switch (one->kind) {
    case Type_Kind_none: break;
    case Type_Kind_var: {
      if (one->var == two->var) {
        result = one;
      }
      else {
        result = sem.type_none;
      }
    } break;
    case Type_Kind_undefined: {
      result = sem.type_undef;
    } break;
    case Type_Kind_type: {
      result = type_type(type_meet(one->type, two->type));
    } break;
    case Type_Kind_scalar: {
      if (one->scalar->kind != two->scalar->kind) {
        result = sem.type_none;
      }
      else if (one->scalar->kind == Scalar_Kind_float) {
        result = type_float_meet(one, two);
      }
      else {
        result = type_int_scalar(sem_scalar_meet(one->scalar, two->scalar));
      }
    } break;
    case Type_Kind_ptr: {
      Type* one_declared = one->pointer->declared;
      Type* two_declared = two->pointer->declared;
      Type* meet         = type_meet(one_declared, two_declared);
      Pointer* pointer = arena_push(sem.perm_arena, sizeof(Pointer));
      pointer->set = hash_set_meet(sem.perm_arena, &one->pointer->set, &two->pointer->set);
      pointer->declared   = meet;
      result = type_pointer(pointer);
    } break;
    case Type_Kind_record: {
      result = sem.type_none;
    } break;
    case Type_Kind_fun: {
      result = sem.type_none;
    } break;
    case Type_Kind_array: {
      result = sem.type_none;
    } break;
    case Type_Kind_span: {
      result = sem.type_none;
    } break;
    case Type_Kind_join_records: {
      result = sem.type_none;
    } break;
    }
  }

  return result;
}

Type* type_join(Type* one, Type* two) {
  if (one == two) return one;
  Type* result = 0;
  if (one->kind == Type_Kind_undefined) {
    result = sem.type_undef;
  }
  else if (two->kind == Type_Kind_undefined) {
    result = sem.type_undef;
  }
  else if (one->kind == Type_Kind_none) {
    result = two;
  }
  else if (two->kind == Type_Kind_none) {
    result = one;
  }
  else if (one->kind == Type_Kind_scalar && two->kind == Type_Kind_scalar) {
    if (one->scalar->kind != two->scalar->kind) {
      sem_error_type_mismatch(sem.current_ir->loc, two, one);
    }
    else if (one->scalar->kind == Scalar_Kind_float) {
      result = type_float_join(one, two);
    }
    else {
      Scalar* scalar = sem_scalar_merge(one->scalar, two->scalar);
      if (has_flag(one->flag, Type_Flag_size_defined) || has_flag(two->flag, Type_Flag_size_defined)) {
        I16 bits_size = max(one->bits_size, two->bits_size);
        Type* merged = type_int_scalar(scalar);
        if (merged->bits_size <= bits_size) {
          result = type_size_defined(bits_size, merged);
        }
        else {
          result = merged;
        }
      }
      else {
        result = type_int_scalar(scalar);
      }
    }
  }
  else if (one->kind == Type_Kind_ptr && two->kind == Type_Kind_ptr) {
    Type* one_declared = one->pointer->declared;
    Type* two_declared = two->pointer->declared;
    if (type_is_same(one_declared, two_declared)) {
      Type* join = type_join(one_declared, two_declared);
      Pointer* pointer = arena_push(sem.perm_arena, sizeof(Pointer));
               pointer->declared   = join;
               pointer->set = hash_set_join(sem.perm_arena, &one->pointer->set, &two->pointer->set);
      result = type_pointer(pointer);
    }
    else {
      sem_error_type_mismatch(sem.current_ir->loc, two, one);
    }
  }
  else if (one->kind == Type_Kind_type && two->kind == Type_Kind_type) {
    Type* join = type_join(one->type, two->type);
    result = type_type(join);
  }
  else if (one->kind == Type_Kind_record && two->kind == Type_Kind_record) {
    Join* join = arena_push(sem.perm_arena, sizeof(Join));
    join->records = hash_set_init(sem.perm_arena, 2);
    hash_set_put(&join->records, one);
    hash_set_put(&join->records, two);
    result = type_join_records(join);
  }
  else if (one->kind == Type_Kind_join_records && two->kind == Type_Kind_join_records) {
    Join* join = arena_push(sem.perm_arena, sizeof(Join));
    join->records = hash_set_join(sem.perm_arena, &one->join->records, &two->join->records);
    result = type_join_records(join);
  }
  else if (one->kind == Type_Kind_join_records && two->kind == Type_Kind_record) {
    Join* join = arena_push(sem.perm_arena, sizeof(Join));
    join->records = hash_set_include(sem.perm_arena, &one->join->records, two);
    result = type_join_records(join);
  }
  else if (one->kind == Type_Kind_record && two->kind == Type_Kind_join_records) {
    Join* join = arena_push(sem.perm_arena, sizeof(Join));
    join->records = hash_set_include(sem.perm_arena, &two->join->records, one);
    result = type_join_records(join);
  }
  else if (one->kind == Type_Kind_array && two->kind == Type_Kind_array) {
    sem_error_text(Diag_Code_unsupported_semantics, sem.current_ir->loc, "joining arrays");
  }
  else {
    sem_error_type_mismatch(sem.current_ir->loc, two, one);
  }
  return result;
}

Type* type_var(Var* var) {
  Type* result = sem.type_none;
  Type* type = &new(sem.types);
        type->kind         = Type_Kind_var;
        type->bits_size    = 64;
        type->bits_align   = 64;
        type->flag         = Type_Flag_size_defined;
        type->var          = var;
  result = type_in_set(type);
  return result;
}

Type* type_pointer(Pointer* pointer) {
  Type* result = sem.type_none;

  I32 i = 0;
  for (;;) {
    i &= sem.pointer_set.cap - 1;
    Pointer* key = sem.pointer_set.keys[i];
    if (!key) {
      sem.pointer_set.keys[i] = pointer;
      break;
    }
    else {
      if (key->declared == pointer->declared) {
        if (hash_set_is_equal(key->set, pointer->set)) {
          arena_release_mark(sem.perm_arena, pointer);
          pointer = key;
          break;
        }
      }
    }
    i++;
  }
  {
    Type* type = &new(sem.types);
          type->kind         = Type_Kind_ptr;
          type->bits_size    = 64;
          type->bits_align   = 64;
          type->flag         = Type_Flag_size_defined;
          type->pointer      = pointer;
    result = type_in_set(type);
  }
  return result;
}

Type* type_pointer_to(Type* type) {
  Pointer* pointer = arena_push(sem.perm_arena, sizeof(Pointer));
           pointer->set = hash_set_init(sem.perm_arena, 1);
           pointer->declared   = type;
  return type_pointer(pointer);
}

Type* type_pointer_cell(Cell* cell, Type* declared) {
  Pointer* pointer = arena_push(sem.perm_arena, sizeof(Pointer));
           pointer->set = hash_set_init(sem.perm_arena, 1);
           pointer->declared   = declared;
  hash_set_put(&pointer->set, cell);
  return type_pointer(pointer);
}

Scalar_Pair scalar_pair_of_ir_binary(Ir* ir) {
  Type_Pair types = type_of_ir_binary(ir);
  Scalar_Pair result = {};
  result.one = types.one->scalar;
  result.two = types.two->scalar;
  return result;
}

Pointer_Pair pointer_pair_of_ir_binary(Ir* ir) {
  Type_Pair types = type_of_ir_binary(ir);
  Pointer_Pair result = {};
  result.one = types.one->pointer;
  result.two = types.two->pointer;
  return result;
}

B8 type_kind_of_ir_binary_operands_equal(Ir* ir, Type_Kind type_kind) {
  Type_Pair pair = type_of_ir_binary(ir);
  return pair.one->kind == type_kind && pair.two->kind == type_kind;
}

Scalar* sem_scalar_meet(Scalar* one, Scalar* two) {
  Scalar* new_scalar = sem_scalar_init(max(one->length, two->length));
  I32 o = 0; I32 t = 0;
  while (o < one->length && t < two->length) {
    I64 lo = max(one->pairs[o].lo, two->pairs[t].lo);
    I64 hi = min(one->pairs[o].hi, two->pairs[t].hi);
    if (lo <= hi) {
      Range pair = { .lo = lo, .hi = hi };
      new_scalar->pairs[new_scalar->length++] = pair;
    }
    if (one->pairs[o].hi < two->pairs[t].hi) {
      o++;
    }
    else {
      t++;
    }
  }
  return new_scalar;
}

Type* type_scalar_no_meet(Scalar* one, Scalar* two) {
  Scalar* new_scalar = sem_scalar_init(max(one->length, two->length));
  I32 o = 0; I32 t = 0;
  Range range1 = one->pairs[o];
  Range range2 = two->pairs[t];
  while (o < one->length && t < two->length) {
    if (range1.hi < range2.lo) {
      // [1,2] [...    | [...
      //       [3, 4]  | [3, 4]
      new_scalar->pairs[new_scalar->length++] = range1;
      range1 = one->pairs[o++];
    }
    else if (range1.lo > range2.hi) {
      //       [3, 4] [.... | [3 4]
      // [1,2] [...         | [...
      new_scalar->pairs[new_scalar->length++] = range2;
      range2 = two->pairs[t++];
    }
    else if (range1.lo == range2.lo && range1.hi == range2.hi) {
      range1 = one->pairs[o++];
      range2 = two->pairs[t++];
    }
    else if (range1.lo == range2.lo && range1.hi > range2.hi) {
      // [1     8] [... | [4  8]
      // [1 3] [...     |    [...
      range1.lo = range2.hi+1;
      range2 = two->pairs[t++];
    }
    else if (range1.lo == range2.lo && range1.hi < range2.hi) {
      // [1 3] [...     |    [...
      // [1     8] [... | [4  8]
      range2.lo = range1.hi+1;
      range1 = one->pairs[o++];
    }
    else if (range1.lo < range2.lo && range1.hi == range2.hi) {
      // [1   3] [...  | [...
      //   [2 3] [...  | [...
      Range range = { .lo = range1.lo, .hi = range2.lo - 1 };
      new_scalar->pairs[new_scalar->length++] = range;
      range1 = one->pairs[o++];
      range2 = two->pairs[t++];
    }
    else if (range1.lo > range2.lo && range1.hi == range2.hi) {
      //   [2 3] [... | [...
      // [1   3] [... | [...
      Range range = { .lo = range2.lo, .hi = range1.lo - 1 };
      new_scalar->pairs[new_scalar->length++] = range;
      range1 = one->pairs[o++];
      range2 = two->pairs[t++];
    }
    else if (range1.lo < range2.lo && range1.hi < range2.hi) {
      // [1...5] [...  |    [...
      //    [3..8]     | [6..8]
      Range range = { .lo = range1.lo, .hi = range2.lo - 1 };
      new_scalar->pairs[new_scalar->length++] = range;
      range2.lo = range1.hi+1;
      range1 = one->pairs[o++];
    }
    else if (range1.lo > range2.lo && range1.hi > range2.hi) {
      //    [3..8]     | [6..8]
      // [1...5] [...  |    [...
      Range range = { .lo = range2.lo, .hi = range1.lo - 1 };
      new_scalar->pairs[new_scalar->length++] = range;
      range1.lo = range2.hi+1;
      range2 = two->pairs[t++];
    }
    else if (range1.lo < range2.lo && range1.hi > range2.hi) {
      // [1         8]  | [4..8]
      //    [2 3] [...  |   [...
      Range range = { .lo = range1.lo, .hi = range2.lo - 1 };
      new_scalar->pairs[new_scalar->length++] = range;
      range1.lo = range2.hi+1;
      range2 = two->pairs[t++];
    }
    else if (range1.lo > range2.lo && range1.hi < range2.hi) {
      //    [2 3] [...  |   [...
      // [1         8]  | [4..8]
      Range range = { .lo = range2.lo, .hi = range1.lo - 1 };
      new_scalar->pairs[new_scalar->length++] = range;
      range2.lo = range1.hi+1;
      range1 = one->pairs[o++];
    }
  }
  while (o < one->length) {
    new_scalar->pairs[new_scalar->length++] = range1;
    range1 = one->pairs[o++];
  }
  while (t < two->length) {
    new_scalar->pairs[new_scalar->length++] = range2;
    range2 = two->pairs[t++];
  }
  return type_int_scalar(new_scalar);
}

Scalar* sem_scalar_exclude(Scalar* scalar, I64 val) {
  Scalar* new_ints = sem_scalar_init(scalar->length+1);
  for (I32 i = 0; i < scalar->length; i++) {
    if (scalar->pairs[i].lo <= val && val <= scalar->pairs[i].hi) {
      if (scalar->pairs[i].lo != val || val != scalar->pairs[i].hi) {
        if (scalar->pairs[i].lo == val) {
          Range pair = { .lo = scalar->pairs[i].lo+1, .hi = scalar->pairs[i].hi };
          new_ints->pairs[new_ints->length++] = pair;
        }
        else if (val == scalar->pairs[i].hi) {
          Range pair = { .lo = scalar->pairs[i].lo, .hi = scalar->pairs[i].hi-1 };
          new_ints->pairs[new_ints->length++] = pair;
        }
        else {
          Range pair1 = { .lo = scalar->pairs[i].lo, .hi = val-1 };
          new_ints->pairs[new_ints->length++] = pair1;
          Range pair2 = { .lo = val+1, .hi = scalar->pairs[i].hi };
          new_ints->pairs[new_ints->length++] = pair2;
        }
      }
      i++;
      for (; i < scalar->length; i++) {
        new_ints->pairs[new_ints->length++] = scalar->pairs[i];
      }
      break;
    }
    else {
      new_ints->pairs[new_ints->length++] = scalar->pairs[i];
    }
  }
  return new_ints;
}

Type* type_float_of_scalar(Type* type, Scalar* scalar) {
  return type_float_scalar(type->scalar->bits_exp, type->scalar->bits_man, scalar);
}

Type* type_scalar_exclude(Scalar* scalar, I64 val) {
  return type_int_scalar(sem_scalar_exclude(scalar, val));
}

Type* sem_join_field_type(Join* join, Str* name) {
  Type* result = sem.type_none;
  for (I32 i = 0; i < join->records.len; i++) {
    Type*   element = join->records.list[i];
    Record* record  = element->record;
    if (record->length == 0) {
      continue;
    }
    I32 position = hash_map_get_i32(record->position_from_name, name);
    if (position < 0) {
      return sem.type_none;
    }
    result = type_join(result, record->types[position]);
  }
  return result;
}

void sem_cell_at_block_init(Block* block, Cell* cell) {
  if (cell->global) {
    I32 length = sem.block_length_max;
    if (!cell->block_types) {
      cell->block_types      = arena_push_zero_type(sem.perm_arena, Type*, length);
      cell->block_relations  = arena_push_zero_type(sem.perm_arena, Relations*, length);
      cell->current_fun = sem.current_fun;
    }
    else if (cell->current_fun != sem.current_fun) {
      memset_zero_type(cell->block_types, Type*, length);
      memset_zero_type(cell->block_relations, Relations*, length);
      cell->current_fun = sem.current_fun;
    }
  }
  else if (!cell->block_types) {
    I32 length = sem.current_fun->blocks->length;
    cell->block_types     = arena_push_zero_type(sem.perm_arena, Type*, length);
    cell->block_relations = arena_push_zero_type(sem.perm_arena, Relations*, length);
    cell->current_fun = sem.current_fun;
  }
}

void sem_cell_at_block_put(Block* block, Cell* cell, Type* type) {
  sem_cell_at_block_init(block, cell);
  cell->block_types[block->id] = type;
}

Type* sem_cell_at_block(Block* block, Cell* cell) {
  sem_cell_at_block_init(block, cell);
  return cell->block_types[block->id];
}

void sem_cell_relations_at_block_put(Block* block, Cell* cell, Relations relations) {
  sem_cell_at_block_init(block, cell);
  Relations* copy = arena_push(sem.perm_arena, sizeof(Relations));
  *copy = relations;
  cell->block_relations[block->id] = copy;
}

Relations* sem_cell_relations_at_block(Block* block, Cell* cell) {
  sem_cell_at_block_init(block, cell);
  return cell->block_relations[block->id];
}

void sem_narrow_cell(Sem_Tasks* tasks, Cell* cell, Type* type);

void sem_narrow_cell(Sem_Tasks* tasks, Cell* cell, Type* type) {
  if (tasks->cell == cell) {
    Type* old_type = sem_cell_at_block(tasks->block, cell);
    assert(old_type);

    Sem_Narrowed* narrowed = arena_push(sem.temp_arena, sizeof(Sem_Narrowed));
                  narrowed->cell  = cell;
                  narrowed->type = old_type;
                  narrowed->next = tasks->narrowed;
    tasks->narrowed = narrowed;

    Type* new_type_but_flag_as_old = &new(sem.types);
        *new_type_but_flag_as_old = *type;
          new_type_but_flag_as_old->flag       = old_type->flag;
          new_type_but_flag_as_old->bits_size  = old_type->bits_size;
          new_type_but_flag_as_old->bits_align = old_type->bits_align;
    type = type_in_set(new_type_but_flag_as_old);

    sem_cell_at_block_put(tasks->block, cell, type);
  }

  Relations* relations = sem_cell_relations_at_block(tasks->block, cell);
  if (relations) {
    Cell* relative = relations->cell;
    Type* joined   = sem.type_none;
    for (I32 i = 0; i < relations->length; i++) {
      Relation relation = relations->base[i];
      Type* lhs = relation.lhs;
      Type* meet = type_meet(type, lhs);
      if (meet != sem.type_none) {
        joined = type_join(joined, relation.rhs);
      }
    }
    sem_narrow_cell(tasks, relative, joined);
  }
}

void sem_type_of_ir_narrow(Sem_Tasks* tasks, Ir* ir, Type* new_type) {
  if (ir->kind == Ir_Kind_int_cast) {
    sem_type_of_ir_narrow(tasks, ir->cast_value, new_type);
  }
  if (ir->kind == Ir_Kind_load) {
    Type* ptr_type = type_of_ir(ir->unary);
    if (ptr_type->kind == Type_Kind_ptr) {
      Pointer* ptr = ptr_type->pointer;
      if (ptr->set.len == 1) {
        Cell* cell = ptr->set.list[0];
        sem_narrow_cell(tasks, cell, new_type);
      }
    }
    else if (ptr_type->kind == Type_Kind_var) {
      sem_narrow_cell(tasks, ptr_type->var->cell, new_type);
    }
  }
}

void sem_type_of_ir_binary_narrow(Sem_Tasks* tasks, Ir* ir, Type* new_type_one, Type* new_type_two) {
  sem_type_of_ir_narrow(tasks, ir->binary.one, new_type_one);
  sem_type_of_ir_narrow(tasks, ir->binary.two, new_type_two);
}

void sem_type_narrow_int_eq(Sem_Tasks* tasks, Ir* ir) {
  Type_Pair pair = type_of_ir_binary(ir);
  Type* new_type;
  if (type_is_float(pair.one) || type_is_float(pair.two)) {
    new_type = type_meet(pair.one, pair.two);
  }
  else {
    Scalar_Pair scalar = scalar_pair_of_ir_binary(ir);
    new_type = type_int_scalar(sem_scalar_meet(scalar.one, scalar.two));
  }
  sem_type_of_ir_binary_narrow(tasks, ir, new_type, new_type);
}

void sem_type_narrow_ptr_eq(Sem_Tasks* tasks, Ir* ir) {
  Pointer_Pair pair = pointer_pair_of_ir_binary(ir);
  Type* meet = type_meet(pair.one->declared, pair.two->declared);
  Pointer* pointer = arena_push(sem.perm_arena, sizeof(Pointer));
           pointer->declared   = meet;
           pointer->set = hash_set_meet(sem.perm_arena, &pair.one->set, &pair.two->set);
  Type* new_type = type_pointer(pointer);
  sem_type_of_ir_binary_narrow(tasks, ir, new_type, new_type);
}

void sem_type_narrow_int_ne(Sem_Tasks* tasks, Ir* ir) {
  Type_Pair pair = type_of_ir_binary(ir);
  if (scalar_is_single(pair.one->scalar)) {
    I64 val = scalar_min(pair.one->scalar);
    Type* new_type_two = type_is_float(pair.two)
      ? type_float_of_scalar(pair.two, sem_scalar_exclude(pair.two->scalar, val))
      : type_scalar_exclude(pair.two->scalar, val);
    sem_type_of_ir_narrow(tasks, ir->binary.two, new_type_two);
  }
  if (scalar_is_single(pair.two->scalar)) {
    I64 val = scalar_min(pair.two->scalar);
    Type* new_type_one = type_is_float(pair.one)
      ? type_float_of_scalar(pair.one, sem_scalar_exclude(pair.one->scalar, val))
      : type_scalar_exclude(pair.one->scalar, val);
    sem_type_of_ir_narrow(tasks, ir->binary.one, new_type_one);
  }
}

void sem_type_narrow_ptr_ne(Sem_Tasks* tasks, Ir* ir) {
  Pointer_Pair pair = pointer_pair_of_ir_binary(ir);
  // TODO: pointer relations
  if (pointer_is_single_cell(pair.one)) {
    Pointer* pointer = arena_push(sem.perm_arena, sizeof(Pointer));
             pointer->set = hash_set_exclude(sem.perm_arena, &pair.two->set, pair.one->set.list[0]);
             pointer->declared   = pair.two->declared;
    Type* new_type_two = type_pointer(pointer);
    sem_type_of_ir_narrow(tasks, ir->binary.two, new_type_two);
  }
  if (pointer_is_single_cell(pair.two)) {
    Pointer* pointer = arena_push(sem.perm_arena, sizeof(Pointer));
             pointer->set = hash_set_exclude(sem.perm_arena, &pair.one->set, pair.two->set.list[0]);
             pointer->declared   = pair.one->declared;
    Type* new_type_one = type_pointer(pointer);
    sem_type_of_ir_narrow(tasks, ir->binary.one, new_type_one);
  }
}

I64 sem_sat_dec(I64 x) { return x == I64_MIN ? I64_MIN : x - 1; }
I64 sem_sat_inc(I64 x) { return x == I64_MAX ? I64_MAX : x + 1; }

Type* sem_type_clamp(Type* type, I64 lo, I64 hi) {
  Scalar* line = sem_scalar_init(1);
  line->length = 1;
  line->pairs[0].lo = lo;
  line->pairs[0].hi = hi;
  Scalar* meet = sem_scalar_meet(type->scalar, line);
  if (type_is_float(type)) {
    return type_float_of_scalar(type, meet);
  }
  return type_int_scalar(meet);
}

Ir_Kind sem_cmp_negate(Ir_Kind op) {
  switch (op) {
  case Ir_Kind_lt: return Ir_Kind_ge;
  case Ir_Kind_le: return Ir_Kind_gt;
  case Ir_Kind_gt: return Ir_Kind_le;
  case Ir_Kind_ge: return Ir_Kind_lt;
  default:         return op;
  }
}

void sem_type_narrow_int_cmp(Sem_Tasks* tasks, Ir* ir, Ir_Kind op) {
  Type_Pair pair = type_of_ir_binary(ir);
  Scalar* ra = pair.one->scalar;
  Scalar* rb = pair.two->scalar;
  I64 amin = scalar_min(ra);
  I64 amax = scalar_max(ra);
  I64 bmin = scalar_min(rb);
  I64 bmax = scalar_max(rb);
  Type* na = 0;
  Type* nb = 0;
  switch (op) {
  case Ir_Kind_lt:
    na = sem_type_clamp(pair.one, I64_MIN, sem_sat_dec(bmax));
    nb = sem_type_clamp(pair.two, sem_sat_inc(amin), I64_MAX);
  break;
  case Ir_Kind_le:
    na = sem_type_clamp(pair.one, I64_MIN, bmax);
    nb = sem_type_clamp(pair.two, amin, I64_MAX);
  break;
  case Ir_Kind_gt:
    na = sem_type_clamp(pair.one, sem_sat_inc(bmin), I64_MAX);
    nb = sem_type_clamp(pair.two, I64_MIN, sem_sat_dec(amax));
  break;
  case Ir_Kind_ge:
    na = sem_type_clamp(pair.one, bmin, I64_MAX);
    nb = sem_type_clamp(pair.two, I64_MIN, amax);
  break;
  default:
    sem_error_text(Diag_Code_unsupported_semantics, ir->loc, "this comparison");
  break;
  }
  sem_type_of_ir_binary_narrow(tasks, ir, na, nb);
}

Type* type_narrow_eqz(Type* type) {
  switch (type->kind) {
  case Type_Kind_scalar: {
    if (type_is_float(type)) {
      B8 have_zero = scalar_have(type->scalar, 0) || scalar_have(type->scalar, -1);
      if (have_zero) {
        Scalar* zeros = sem_scalar_init(1);
        zeros->length = 1;
        zeros->pairs[0].lo = -1;
        zeros->pairs[0].hi = 0;
        Scalar* meet = sem_scalar_meet(type->scalar, zeros);
        return type_float_of_scalar(type, meet);
      }
      return 0;
    }
    B8 have_zero = scalar_have(type->scalar, 0);
    if (have_zero) {
      return sem.type_zero;
    }
    else {
      return 0;
    }
  } break;
  default: break;
  }
  return type;
}

Type* type_narrow_nez(Type* type) {
  switch (type->kind) {
  case Type_Kind_scalar: {
    if (type_is_float(type)) {
      Scalar* nonzero = sem_scalar_exclude(type->scalar, 0);
      nonzero = sem_scalar_exclude(nonzero, -1);
      return type_float_of_scalar(type, nonzero);
    }
    return type_scalar_exclude(type->scalar, 0);
  } break;
  default: break;
  }
  return type;
}

void sem_narrow_nez_ir(Sem_Tasks* tasks, Ir* cond_ir) {
  // cond_ir != 0
  switch (cond_ir->kind) {
  case Ir_Kind_logic_and: {
    sem_narrow_nez_ir(tasks, cond_ir->binary.one->binary.one);
    sem_narrow_nez_ir(tasks, cond_ir->binary.one->binary.two);
  } break;
  case Ir_Kind_logic_or: {
    Type* one = type_of_ir(cond_ir->binary.one->binary.one);
    Type* two = type_of_ir(cond_ir->binary.one->binary.two);
    if (type_is_false(one)) sem_narrow_nez_ir(tasks, cond_ir->binary.one->binary.two);
    if (type_is_false(two)) sem_narrow_nez_ir(tasks, cond_ir->binary.one->binary.one);
  } break;
  case Ir_Kind_eq: {
    if (type_kind_of_ir_binary_operands_equal(cond_ir, Type_Kind_scalar)) {
      sem_type_narrow_int_eq(tasks, cond_ir);
    }
    else if (type_kind_of_ir_binary_operands_equal(cond_ir, Type_Kind_ptr)) {
      sem_type_narrow_ptr_eq(tasks, cond_ir);
    }
    else {
      sem_error_binary_operand(cond_ir, "comparison");
    }
  } break;
  case Ir_Kind_ne: {
    if (type_kind_of_ir_binary_operands_equal(cond_ir, Type_Kind_scalar)) {
      sem_type_narrow_int_ne(tasks, cond_ir);
    }
    else if (type_kind_of_ir_binary_operands_equal(cond_ir, Type_Kind_ptr)) {
      sem_type_narrow_ptr_ne(tasks, cond_ir);
    }
    else {
      sem_error_binary_operand(cond_ir, "comparison");
    }
  } break;
  case Ir_Kind_lt: case Ir_Kind_le:
  case Ir_Kind_gt: case Ir_Kind_ge: {
    if (type_kind_of_ir_binary_operands_equal(cond_ir, Type_Kind_scalar)) {
      sem_type_narrow_int_cmp(tasks, cond_ir, cond_ir->kind);
    }
  } break;
  case Ir_Kind_load: {
    Type* ptr_type = type_of_ir(cond_ir->unary);
    if (ptr_type->kind == Type_Kind_ptr) {
      Pointer* ptr = ptr_type->pointer;
      if (hash_set_exists(&ptr->set, tasks->cell)) {
        Type* new_type = type_narrow_nez(tasks->type);
        if (new_type) sem_narrow_cell(tasks, tasks->cell, new_type);
      }
    }
  } break;
  default: {} break;
  }
}

void sem_narrow_eqz_ir(Sem_Tasks* tasks, Ir* cond_ir) {
  // cond_ir == 0
  switch (cond_ir->kind) {
  case Ir_Kind_logic_and: {
    Type* one = type_of_ir(cond_ir->binary.one->binary.one);
    Type* two = type_of_ir(cond_ir->binary.one->binary.two);
    if (type_is_true(one)) sem_narrow_eqz_ir(tasks, cond_ir->binary.one->binary.two);
    if (type_is_true(two)) sem_narrow_eqz_ir(tasks, cond_ir->binary.one->binary.one);
  } break;
  case Ir_Kind_logic_or: {
    sem_narrow_eqz_ir(tasks, cond_ir->binary.one->binary.one);
    sem_narrow_eqz_ir(tasks, cond_ir->binary.one->binary.two);
  } break;
  case Ir_Kind_eq: {
    if (type_kind_of_ir_binary_operands_equal(cond_ir, Type_Kind_scalar)) {
      sem_type_narrow_int_ne(tasks, cond_ir);
    }
    else if (type_kind_of_ir_binary_operands_equal(cond_ir, Type_Kind_ptr)) {
      sem_type_narrow_ptr_ne(tasks, cond_ir);
    }
    else {
      sem_error_binary_operand(cond_ir, "comparison");
    }
  } break;
  case Ir_Kind_ne: {
    if (type_kind_of_ir_binary_operands_equal(cond_ir, Type_Kind_scalar)) {
      sem_type_narrow_int_eq(tasks, cond_ir);
    }
    else if (type_kind_of_ir_binary_operands_equal(cond_ir, Type_Kind_ptr)) {
      sem_type_narrow_ptr_eq(tasks, cond_ir);
    }
    else {
      sem_error_binary_operand(cond_ir, "comparison");
    }
  } break;
  case Ir_Kind_lt: case Ir_Kind_le:
  case Ir_Kind_gt: case Ir_Kind_ge: {
    if (type_kind_of_ir_binary_operands_equal(cond_ir, Type_Kind_scalar)) {
      sem_type_narrow_int_cmp(tasks, cond_ir, sem_cmp_negate(cond_ir->kind));
    }
  } break;
  case Ir_Kind_load: {
    Type* ptr_type = type_of_ir(cond_ir->unary);
    if (ptr_type->kind == Type_Kind_ptr) {
      Pointer* ptr = ptr_type->pointer;
      if (hash_set_exists(&ptr->set, tasks->cell)) {
        Type* new_type = type_narrow_eqz(tasks->type);
        if (new_type) sem_narrow_cell(tasks, tasks->cell, new_type);
      }
    }
  } break;
  default: {} break;
  }
}

void sem_unnarrow(Sem_Tasks* tasks) {
  while (tasks->narrowed) {
    Sem_Narrowed* narrowed = tasks->narrowed;
    sem_cell_at_block_put(tasks->block, narrowed->cell, narrowed->type);
    tasks->narrowed = narrowed->next;
  }
  sem_cell_at_block_put(tasks->block, tasks->cell, tasks->type);
}

B8 sem_dominates(Block* one, Block* two);
Type* type_of_cell(Block* block, Cell* cell, Type* declared) {
  if (declared && has_flag(declared->flag, Type_Flag_comptime_const)) {
    return declared;
  }
  {
    Type* type = sem_cell_at_block(block, cell);
    if (type) return type;
  }

  Type* result = 0;

  if (block->is_loop_head) {
    if (declared) {
      result = declared;
    }
    else {
      result = sem.type_none;
    }
    sem_cell_at_block_put(block, cell, result);

    for (I32 i = 0; i < block->preds.length; i++) {
      Block* pred = block->preds.base[i];
      if (!sem_dominates(block, pred)) {
        if (pred->state == Block_State_reachable || block->state < Block_State_reachable) {
          Type* pred_type = type_of_cell(pred, cell, declared);
          if (pred_type == sem.type_undef) {
            result = sem.type_undef;
            break;
          }
        }
      }
    }
  }
  else if (block->preds.length > 0) {
    sem_cell_at_block_put(block, cell, sem.type_none);
    Type* type = sem.type_none;
    for (I32 i = 0; i < block->preds.length; i++) {
      Block* pred = block->preds.base[i];
      if (pred->state == Block_State_reachable || block->state < Block_State_reachable) {
        if (pred->kind == Block_Kind_branch) {
          void* temp_arena_mark = arena_mark(sem.temp_arena);
          Sem_Tasks tasks = {};
          tasks.block = pred;
          tasks.cell = cell;
          tasks.type = type_of_cell(pred, cell, declared);
          if (pred->branch.nez.to_block == block) {
            sem_narrow_nez_ir(&tasks, pred->branch.cond);
            Type* pred_type = type_of_cell(pred, cell, declared);
            type = type_join(type, pred_type);
            sem_unnarrow(&tasks);
          }
          else if (pred->branch.eqz.to_block == block) {
            sem_narrow_eqz_ir(&tasks, pred->branch.cond);
            Type* pred_type = type_of_cell(pred, cell, declared);
            type = type_join(type, pred_type);
            sem_unnarrow(&tasks);
          }
          arena_release_mark(sem.temp_arena, temp_arena_mark);
        }
        else if (pred->kind == Block_Kind_jump) {
          Type* pred_type = type_of_cell(pred, cell, declared);
          type = type_join(type, pred_type);
        }
      }
    }
    result = type;
  }
  else {
    result = declared;
  }
  sem_cell_at_block_put(block, cell, result);
  return result;
}

Type* type_of_cell_defined(Block* block, Cell* cell, Type* declared, Loc loc) {
  Type* result = sem.type_none;
  if (declared && declared->kind == Type_Kind_record) {
    Record* record = declared->record;
    Record* new_record = arena_push(sem.perm_arena, sizeof(Record));
            new_record->types   = arena_push_type(sem.perm_arena, Type, record->length);
            new_record->length  = record->length;
            new_record->offsets = record->offsets;
            new_record->names   = record->names;
            new_record->position_from_name   = record->position_from_name;
    for (I32 i = 0; i < record->length; i++) {
      Type* type = type_of_cell_defined(block, &cell->cells->base[i], record->types[i], loc);
      new_record->types[i] = type;
    }
    result = type_record(new_record);
  }
  else if (declared && declared->kind == Type_Kind_join_records) {
    result = type_of_cell(block, cell, declared);
    if (result == sem.type_undef) {
      Str* name = sem.str_anon; // TODO:
      sem_error_name(Diag_Code_not_assigned, loc, name);
    }
    else if (result->join->records.len == 1) {
      Type* element = result->join->records.list[0];
      Record* record = element->record;
      Record* new_record = arena_push(sem.perm_arena, sizeof(Record));
              new_record->types   = arena_push_type(sem.perm_arena, Type, record->length);
              new_record->length  = record->length;
              new_record->offsets = record->offsets;
              new_record->names   = record->names;
              new_record->position_from_name   = record->position_from_name;
      for (I32 i = 0; i < record->length; i++) {
        I32 offset = record->offsets[i];
        Cell* cell_kid = sem_cell_find(cell->cells, offset);
        Type* type_kid = type_of_cell_defined(block, cell_kid, record->types[i], loc);
        new_record->types[i] = type_kid;
      }
      result = type_record(new_record);
    }
  }
  else {
    result = type_of_cell(block, cell, declared);
    if (result == sem.type_undef) {
      Str* name = sem.str_anon; // TODO:
      sem_error_name(Diag_Code_not_assigned, loc, name);
    }
  }
  return result;
}

Type* type_auto_cast(Block* block, Ir** ir, Type* from, Type* to) {
  if (type_is_same(from, to)) {
    return from;
  }
  Type* result = 0;
  if (from->kind == to->kind) {
    switch (from->kind) {
    case Type_Kind_scalar: {
      if (from->scalar->kind == Scalar_Kind_float && to->scalar->kind == Scalar_Kind_float) {
        result = type_float_cast(from, to);
        if (ir) {
          *ir = sem_push_float_cast(block, *ir, result);
        }
      }
      else if (from->scalar->kind == Scalar_Kind_int && to->scalar->kind == Scalar_Kind_float) {
        result = to;
        if (ir) {
          *ir = sem_push_float_from_int_cast(block, *ir, result);
        }
      }
      else if (from->scalar->kind == Scalar_Kind_int && to->scalar->kind == Scalar_Kind_int) {
        if (ir) {
          *ir = sem_push_int_extend(block, *ir, to->bits_size);
          result = type_of_ir(*ir);
        }
        else {
          result = &new(sem.types);
          *result = *from;
          result->flag       = to->flag;
          result->bits_size  = to->bits_size;
          result->bits_align = align_up(to->bits_size, 8);
        }
      }
    } break;
    case Type_Kind_record: {
      I32 length = from->record->length;
      Record* new_record  = type_record_init(length);
      for (I32 i = 0; i < length; i++) {
        Field field = type_record_get_by_position(from->record, i);
        Field field_var;
        if (field.name) {
          field_var = type_record_get_by_name(to->record, field.name);
          if (field_var.pos < 0) {
            sem_error_name(Diag_Code_unknown_field, sem.current_loc, field.name);
          }
          new_record->names[i] = field_var.name;
          hash_map_put_i32(&new_record->position_from_name, field_var.name, i);
        }
        else {
          if (i >= to->record->length) {
            sem_error_type_mismatch(sem.current_loc, to, from);
          }
          field_var = type_record_get_by_position(to->record, i);
        }
        new_record->types[i] = type_auto_cast(block, 0, field.type, field_var.type);
      }
      result = type_record(new_record);

      if (ir) {
        *ir = sem_push_record_cast(block, *ir, result);
      }
    } break;
    case Type_Kind_array: {
      Array* new_array;
      I32 length = to->array->length;
      new_array = type_array_init(length);
      for (I32 i = 0; i < length; i++) {
        Type* from_type = from->array->types[i];
        Type* to_type = to->array->types[i];
        if (!type_is_same(from_type, to_type)) {
          new_array->types[i] = from_type;
        }
        else {
          new_array->types[i] = type_auto_cast(block, 0, from_type, to_type);
        }
      }
      new_array->of_type = type_auto_cast(block, 0, from->array->of_type, to->array->of_type);
      result = type_array(new_array);
      if (ir) {
        *ir = sem_push_array_cast(block, *ir, result);
      }
    } break;
    default: {
      sem_error_type_mismatch(sem.current_ir->loc, to, from);
    }
    }
  }
  else if (to->kind == Type_Kind_ptr) {
    if (from->kind == Type_Kind_array) {
      Type* declared = from->array->of_type;
      result = type_pointer_to(declared);
    }
    else if (from->kind == Type_Kind_var) {
      Type* declared = sem_declare_resolve(from->var);
      result = type_pointer_cell(from->var->cell, declared);
    }
    else {
      sem_error_type_mismatch(sem.current_ir->loc, to, from);
    }
  }
  else if (to->kind == Type_Kind_span) {
    if (from->kind == Type_Kind_array) {
      Span* span = arena_push(sem.perm_arena, sizeof(Span));
      span->length = type_size_defined(64, type_int(from->array->length));
      span->of_type = from->array->of_type;
      result = type_span(span);

      if (ir) {
        Ir* two = *ir;
        if (two->kind == Ir_Kind_load) {
          Ir* ptr_loaded = two->unary;
          Ir  ir_sem = { Ir_Kind_span_from_array_cast, .cast_value = ptr_loaded };
          Ir* ir_new = sem_push_ir(block, ir_sem);
          type_of_ir_put(ir_new, result);
          *ir = ir_new;
        }
        else {
          Var* var = &new(sem.vars);
               var->kind   = Var_Kind_none;
               var->state  = Var_State_unresolved;
               var->cell   = arena_push_zero_type(sem.perm_arena, Cell, 1);
               var->cell->global = sem.current_fun->global;
               var->name   = sem.str_anon;
               var->declared_ir = two;

          sem_declare_resolve(var);
          Ir* ir_var = 0;
          {
            Ir  ir_sem = { Ir_Kind_var, .var = var };
            ir_var = sem_push_ir(block, ir_sem);
            Type* type_var = type_pointer_cell(ir_var->var->cell, ir_var->var->declared);
            type_of_ir_put(ir_var, type_var);
          }

          {
            Ir  ir_sem = { Ir_Kind_store, .binary = { .one = ir_var, .two = two } };
            Ir* ir_new = sem_push_ir(block, ir_sem);
            type_of_ir_put(ir_new, sem.type_none);
          }

          {
            Ir  ir_sem = { Ir_Kind_span_from_array_cast, .cast_value = ir_var };
            Ir* ir_new = sem_push_ir(block, ir_sem);
            type_of_ir_put(ir_new, result);
            *ir = ir_new;
          }

        }
      }
    }
    else {
      sem_error_type_mismatch(sem.current_ir->loc, to, from);
    }
  }
  else {
    sem_error_type_mismatch(sem.current_ir->loc, to, from);
  }
  return result;
}

Type* type_cast(Block* block, Ir** ir, Type* from, Type* to) {
  Type* result = type_auto_cast(block, ir, from, to);
  if (!result) {
    if (from->kind == to->kind) {
      switch (from->kind) {
      case Type_Kind_scalar: {
        if (from->scalar->kind == Scalar_Kind_float && to->scalar->kind == Scalar_Kind_int) {
          result = to;
          *ir = sem_push_int_from_float_cast(block, *ir, result);
        }
        else {
          sem_error_type_mismatch(sem.current_ir->loc, to, from);
        }
      } break;
      default: {
        sem_error_type_mismatch(sem.current_ir->loc, to, from);
      }
      }
    }
    else {
      sem_error_type_mismatch(sem.current_ir->loc, to, from);
    }
  }
  return result;
}

void type_of_cell_put(Block* block, Ir** ir, Cell* cell, Type* declared, Type* type) {
  if (!declared) {
    sem_cell_at_block_put(block, cell, type);
  }
  else if (has_flag(declared->flag, Type_Flag_comptime_const)) {
    sem_error_type(Diag_Code_assign_to_constant, sem.current_ir->loc, declared);
  }
  else if (type_is_subtype(block, type, declared)) {
    type = type_auto_cast(block, ir, type, declared);

    if (type->kind == Type_Kind_record) {
      for (I32 i = 0; i < type->record->length; i++) {
        Field field = type_record_get_by_position(type->record, i);
        Field field_decl;
        if (field.name) {
          field_decl = type_record_get_by_name(declared->record, field.name);
          if (field_decl.pos < 0) {
            sem_error_name(Diag_Code_unknown_field, sem.current_ir->loc, field.name);
          }
        }
        else {
          if (i >= declared->record->length) {
            sem_error_type_mismatch(sem.current_ir->loc, declared, type);
          }
          field_decl = type_record_get_by_position(declared->record, i);
        }
        type_of_cell_put(block, 0, &cell->cells->base[field_decl.pos], declared->record->types[i], field.type);
      }
    }
    else if (type->kind == Type_Kind_array) {
      Array* array = type->array;
      I32 length = array->length;
      for (I32 i = 0; i < length; i++) {
        type_of_cell_put(block, 0, &cell->cells->base[i], declared->array->of_type, array->types[i]);
      }
    }

    Relations* relations = sem_cell_relations_at_block(block, cell);
    if (relations) {
      Cell* relative = relations->cell;
      Join* new_join = arena_push(sem.perm_arena, sizeof(Join));
            new_join->records = hash_set_init(sem.perm_arena, relations->length);
      for (I32 i = 0; i < relations->length; i++) {
        Relation relation = relations->base[i];
        Type* lhs = relation.lhs;
        Type* meet = type_meet(type, lhs);
        if (meet != sem.type_none) {
          hash_set_put(&new_join->records, relation.rhs);
        }
      }
      Type* joined = type_join_records(new_join);
      sem_cell_at_block_put(block, relative, joined);
    }

    sem_cell_at_block_put(block, cell, type);
  }
  else {
    sem_error_type_mismatch(sem.current_ir->loc, declared, type);
  }
}

Type* type_of_fun(Fun* fun) {
  return fun->type;
}

void sem_block(Block* block);
void sem_block_preds_init(Block* block);

void sem_record_declare_fields(Cell* cell, Type* type) {
  if (type->kind == Type_Kind_record) {
    fa_init_zero(sem.perm_arena, cell->cells, type->record->length);
    for (I32 i = 0; i < type->record->length; i++) {
      cell->cells->base[i].global = cell->global;
    }
  }
  else if (type->kind == Type_Kind_join_records) {
    Join* join = type->join;
    I32 total_length = 0;
    for (I32 i = 0; i < join->records.len; i++) {
      Type* element = join->records.list[i];
      total_length += element->record->length;
    }
    fa_init_zero(sem.perm_arena, cell->cells, total_length);

    // v:(t:I8; a:I32) \ (t:I8; b:I16; c:I16)
    // cells: [0, 16, 32]
    for (I32 i = 0; i < join->records.len; i++) {
      Type* element = join->records.list[i];
      Record* record = element->record;
      for (I32 j = 0; j < record->length; j++) {
        I32 offset = record->offsets[j];
        if (offset >= 0) {
          sem_cell_get_or_add(cell->cells, offset);
        }
      }
    }
  }
  else if (type->kind == Type_Kind_array) {
    Array* array = type->array;
    I32 length = array->length;
    fa_init_zero(sem.perm_arena, cell->cells, length + 1);
    cell->cells->base[0].global = cell->global;
    Type* type_item = array->of_type;
    if (type_item->kind == Type_Kind_type) {
      type_item = type_item->type;
    }
    for (I32 i = 0; i < length; i++) {
      cell->cells->base[i+1].global = cell->global;
    }
  }
  else if (type->kind == Type_Kind_span) {
    fa_init_zero(sem.perm_arena, cell->cells, 2);
    cell->cells->base[0].global = cell->global;
    cell->cells->base[1].global = cell->global;
  }
  return;
}

Type* sem_declare_resolve(Var* var) {
  if (var->state == Var_State_resolved) return var->declared;
  if (var->state == Var_State_resolving) {
    sem_error_name(Diag_Code_cyclic_declaration, var->loc, var->name);
  }
  var->state = Var_State_resolving;

  if (var->blocks) {
    for (I32 i = 0; i < var->blocks->length; i++) {
      Block* block = var->blocks->base[i];
      sem_block_preds_init(block);
      sem_block(block);
    }
  }
  Type* type = 0;
  if (var->declared_ir) {
    type = type_of_ir(var->declared_ir);
    if (type) {
      if (type->kind == Type_Kind_type) {
        type = type->type;
      }
      var->declared = type;
      sem_var_kind(var);
      sem_record_declare_fields(var->cell, type);
    }
  }
  var->state = Var_State_resolved;
  return type;
}

void sem_cell_not_assigned(Block* block, Cell* cell) {
  if (cell->cells) {
    for (I32 i = 0; i < cell->cells->length; i++) {
      sem_cell_not_assigned(block, &cell->cells->base[i]);
    }
  }
  sem_cell_at_block_put(block, cell, sem.type_undef);
}

Type* sem_fun(Fun* fun);

B8 type_has_field(Type* type, Str* name) {
  B8 result = false;
  if (type->kind == Type_Kind_record) {
    I32 pos = hash_map_get_i32(type->record->position_from_name, name);
    if (pos >= 0) {
      result = true;
    }
  }
  else if (type->kind == Type_Kind_join_records) {
    Join* join = type->join;
    result = true;
    for (I32 i = 0; i < join->records.len; i++) {
      Type* element = join->records.list[i];
      Record* record = element->record;
      if (record->length > 0) {
        I32 pos = hash_map_get_i32(record->position_from_name, name);
        if (pos < 0) {
          result = false;
          break;
        }
      }
    }
  }
  return result;
}

Type* sem_name_offset(Block* block, Ir* ir) {
  Type* result = sem.type_none;
  Type* of_type = type_of_ir(ir->name_offset.of);
  if (of_type->kind == Type_Kind_ptr) {
    Pointer* ptr = of_type->pointer;
    if (of_type->pointer->set.len > 0) {
      Cell* first_cell  = ptr->set.list[0];
      Field first_field = sem_get_field_by_name(block, ir, first_cell, ptr->declared, ir->name_offset.at);
      Hash_Set set = hash_set_init(sem.perm_arena, ptr->set.len);
      Type* declared = sem.type_none;
      for (I32 i = 1; i < ptr->set.len; i++) {
        Cell* cell   = ptr->set.list[i];
        Field field = sem_get_field_by_name(block, ir, cell, ptr->declared, ir->name_offset.at);
        if (field.offset != first_field.offset) {
          sem_error_name(Diag_Code_join_field_mismatch, ir->loc, ir->name_offset.at);
        }
        else {
          declared = type_meet(declared, field.type);
          hash_set_put(&set, field.cell);
        }
      }

      Pointer* pointer = arena_push(sem.perm_arena, sizeof(Pointer));
               pointer->declared = first_field.type;
               pointer->set = set;
      hash_set_put(&set, first_field.cell);
      result = type_pointer(pointer);
    }
    else {
      Type* declared = ptr->declared;
      if (declared->kind == Type_Kind_record) {
        Field field = type_record_get_by_name(declared->record, ir->name_offset.at);
        if (field.pos < 0) {
          sem_error_name(Diag_Code_unknown_field, ir->loc, ir->name_offset.at);
        }
        result = type_pointer_to(field.type);
      }
      else {
        sem_error_type(Diag_Code_invalid_field_base, ir->loc, declared);
      }
    }
  }
  else if (of_type->kind == Type_Kind_var) {
    Var*  var      = of_type->var;
    Type* declared = sem_declare_resolve(var);
    Field field    = sem_get_field_by_name(block, ir, var->cell, declared, ir->name_offset.at);
    Pointer* pointer = arena_push(sem.perm_arena, sizeof(Pointer));
             pointer->declared = field.type;
             pointer->set = hash_set_init(sem.perm_arena, 1);
    hash_set_put(&pointer->set, field.cell);
    result = type_pointer(pointer);
  }
  else if (of_type->kind == Type_Kind_record) {
    Field field = type_record_get_by_name(of_type->record, ir->name_offset.at);
    if (field.pos < 0) {
      sem_error_name(Diag_Code_unknown_field, ir->loc, ir->name_offset.at);
    }
    result = field.type;
  }
  else {
    sem_error_operand(ir->loc, ".", of_type);
  }
  return result;
}

void sem_ir(Block* block, Ir* ir) {
  I32 irid = ir - sem.irs.base;
  if (sem.type_of_irs[irid]) {
    return;
  }
  // printf("  r%ld\n", ir-sem.irs.base);
  Ir* saved_ir = sem.current_ir;
  Loc saved_loc = sem.current_loc;
  sem.current_ir = ir;
  sem.current_loc = ir->loc;
  Type* result = 0;
  switch (ir->kind) {
  case Ir_Kind_none: {
    result = sem.type_none;
  } break;
  case Ir_Kind_len: {
    result = sem.fun_len;
  } break;
  case Ir_Kind_bits: {
    result = sem.fun_bits;
  } break;
  case Ir_Kind_foreign: {
    result = sem.rec_foreign;
  } break;
  case Ir_Kind_type: {
    result = sem.fun_type_type;
  } break;
  case Ir_Kind_int: {
    I64 i64 = ir->i64;
    result  = type_int(i64);
  } break;
  case Ir_Kind_float: {
    F64 f64 = ir->f64;
    result  = type_float(f64);
  } break;
  case Ir_Kind_str: {
    Array* str_array = type_array_init(ir->str->length);
    str_array->of_type = sem.bytes_range;
    I32 length = 0;
    for (I32 i = 0; i < ir->str->length; i++) {
      C8 raw = ir->str->base[i];
      C8 val = 0;
      if (raw == '\\') {
        i++;
        if (i >= ir->str->length) {
          sem_error_text(Diag_Code_invalid_escape, ir->loc, "\\");
        }
        raw = ir->str->base[i];
        if (raw == 'x') {
          sem_error_text(Diag_Code_unsupported_semantics, ir->loc,
                         "hex escapes in string literals");
        }
        else {
          C8 escape_to_char[256] = {
            ['0'] = '\0',
            ['\''] = '\'',
            ['"'] = '"',
            ['\\'] = '\\',
            ['n'] = '\n',
            ['r'] = '\r',
            ['t'] = '\t',
            ['v'] = '\v',
            ['b'] = '\b',
            ['a'] = '\a',
          };
          I8 index = raw;
          val = escape_to_char[index];
          if (val == 0 && raw != '0') {
            C8* text = arena_push(sem.perm_arena, 3);
            text[0] = '\\';
            text[1] = raw;
            text[2] = '\0';
            sem_error_text(Diag_Code_invalid_escape, ir->loc, text);
          }
        }
      }
      else {
        val = raw;
      }
      Type* int_type = type_int(val);
      str_array->types[length++] = type_size_defined(8, int_type);
    }

    str_array->length = length;
    result = type_array(str_array);
  } break;
  case Ir_Kind_arg: {
    result = type_var(ir->var);
    type_of_cell_put(block, 0, ir->var->cell, ir->var->declared, ir->var->declared);
  } break;
  case Ir_Kind_var: {
    result = type_var(ir->var);
    sem_cell_not_assigned(block, ir->var->cell);
  } break;
  case Ir_Kind_join: {
    Type_Pair pair = type_of_ir_binary(ir);
    result = type_join(pair.one, pair.two);
  } break;
  case Ir_Kind_add: {
    Type_Pair types = type_of_ir_binary(ir);
    if (types.one->kind == Type_Kind_scalar && types.two->kind == Type_Kind_scalar) {
      if (type_is_float(types.one) && type_is_float(types.two)) {
        result = type_float_full(types.one->scalar->bits_exp, types.one->scalar->bits_man);
      }
      else if (type_is_int(types.one) && type_is_int(types.two)) {
        Scalar_Pair pair = scalar_pair_of_ir_binary(ir);
        Range one = scalar_limits(pair.one);
        Range two = scalar_limits(pair.two);
        Range range = { one.lo+two.lo, one.hi+two.hi };
        result = sem_scalar_reflow_binary(block, ir, range, types);
      }
      else if (type_is_float(types.one)) {
        type_auto_cast(block, &ir->binary.two, types.two, types.one);
        result = type_float_full(types.one->scalar->bits_exp, types.one->scalar->bits_man);
      }
      else if (type_is_float(types.two)) {
        type_auto_cast(block, &ir->binary.one, types.one, types.two);
        result = type_float_full(types.two->scalar->bits_exp, types.two->scalar->bits_man);
      }
    }
    else {
      sem_error_binary_operand(ir, "+");
    }
  } break;
  case Ir_Kind_sub: {
    Type_Pair types = type_of_ir_binary(ir);
    if (types.one->kind == Type_Kind_scalar && types.two->kind == Type_Kind_scalar) {
      if (type_is_float(types.one) && type_is_float(types.two)) {
        result = type_float_full(types.one->scalar->bits_exp, types.one->scalar->bits_man);
      }
      else if (type_is_int(types.one) && type_is_int(types.two)) {
        Scalar_Pair pair = scalar_pair_of_ir_binary(ir);
        Range one = scalar_limits(pair.one);
        Range two = scalar_limits(pair.two);
        I64 a = one.hi - two.hi;
        I64 b = one.hi - two.lo;
        I64 c = one.lo - two.hi;
        I64 d = one.lo - two.lo;
        Range range = { min(min(min(a, b), c), d), max(max(max(a, b), c), d) };
        result = sem_scalar_reflow_binary(block, ir, range, types);
      }
      else if (type_is_float(types.one)) {
        type_auto_cast(block, &ir->binary.two, types.two, types.one);
        result = type_float_full(types.one->scalar->bits_exp, types.one->scalar->bits_man);
      }
      else if (type_is_float(types.two)) {
        type_auto_cast(block, &ir->binary.one, types.one, types.two);
        result = type_float_full(types.two->scalar->bits_exp, types.two->scalar->bits_man);
      }
    }
    else {
      assert(0);
      sem_error_binary_operand(ir, "-");
    }
  } break;
  case Ir_Kind_mul: {
    Type_Pair types = type_of_ir_binary(ir);
    if (types.one->kind == Type_Kind_scalar && types.two->kind == Type_Kind_scalar) {
      if (type_is_float(types.one) && type_is_float(types.two)) {
        result = type_float_full(types.one->scalar->bits_exp, types.one->scalar->bits_man);
      }
      else if (type_is_int(types.one) && type_is_int(types.two)) {
        Scalar_Pair pair = scalar_pair_of_ir_binary(ir);
        Range one = scalar_limits(pair.one);
        Range two = scalar_limits(pair.two);
        I64 a = 0;
        I64 b = 0;
        I64 c = 0;
        I64 d = 0;
        B8 overflow = false;
        overflow |= __builtin_mul_overflow(one.lo, two.lo, &a);
        overflow |= __builtin_mul_overflow(one.hi, two.lo, &b);
        overflow |= __builtin_mul_overflow(one.lo, two.hi, &c);
        overflow |= __builtin_mul_overflow(one.hi, two.hi, &d);
        Range range;
        if (overflow) {
          range = (Range){ .lo = I64_MIN, .hi = I64_MAX };
        }
        else {
          range = (Range){ .lo = min(a, min(b, min(c, d))), .hi = max(a, max(b, max(c, d))) };
        }
        result = sem_scalar_reflow_binary(block, ir, range, types);
      }
      else if (type_is_float(types.one)) {
        type_auto_cast(block, &ir->binary.two, types.two, types.one);
        result = type_float_full(types.one->scalar->bits_exp, types.one->scalar->bits_man);
      }
      else if (type_is_float(types.two)) {
        type_auto_cast(block, &ir->binary.one, types.one, types.two);
        result = type_float_full(types.two->scalar->bits_exp, types.two->scalar->bits_man);
      }
    }
    else {
      sem_error_binary_operand(ir, "*");
    }
  } break;
  case Ir_Kind_div: {
    Type_Pair types = type_of_ir_binary(ir);
    if (types.one->kind == Type_Kind_scalar && types.two->kind == Type_Kind_scalar) {
      if (type_is_float(types.one) && type_is_float(types.two)) {
        result = type_float_full(types.one->scalar->bits_exp, types.one->scalar->bits_man);
      }
      else if (type_is_int(types.one) && type_is_int(types.two)) {
        Scalar_Pair pair = scalar_pair_of_ir_binary(ir);
        I64 max_one = scalar_max(pair.one);
        I64 max_two = scalar_max(pair.two);
        I64 min_one = scalar_min(pair.one);
        I64 min_two = scalar_min(pair.two);
        I64 max = max_one / min_two;
        I64 min = min_one / max_two;
        Range range = { .lo = min, .hi = max };
        result = sem_scalar_reflow_binary(block, ir, range, types);
      }
      else if (type_is_float(types.one)) {
        type_auto_cast(block, &ir->binary.two, types.two, types.one);
        result = type_float_full(types.one->scalar->bits_exp, types.one->scalar->bits_man);
      }
      else if (type_is_float(types.two)) {
        type_auto_cast(block, &ir->binary.one, types.one, types.two);
        result = type_float_full(types.two->scalar->bits_exp, types.two->scalar->bits_man);
      }
    }
    else {
      sem_error_binary_operand(ir, "/");
    }
  } break;
  case Ir_Kind_rem: {
    Type_Pair types = type_of_ir_binary(ir);
    if (types.one->kind == Type_Kind_scalar && types.two->kind == Type_Kind_scalar) {
      if (type_is_float(types.one) && type_is_float(types.two)) {
        result = type_float_full(types.one->scalar->bits_exp, types.one->scalar->bits_man);
      }
      else if (type_is_int(types.one) && type_is_int(types.two)) {
        Scalar_Pair pair = scalar_pair_of_ir_binary(ir);
        I64 max_two = scalar_max(pair.two);
        Range range  = { .lo = 0, .hi = max_two-1 };
        result = sem_scalar_reflow_binary(block, ir, range, types);
      }
      else if (type_is_float(types.one)) {
        type_auto_cast(block, &ir->binary.two, types.two, types.one);
        result = type_float_full(types.one->scalar->bits_exp, types.one->scalar->bits_man);
      }
      else if (type_is_float(types.two)) {
        type_auto_cast(block, &ir->binary.one, types.one, types.two);
        result = type_float_full(types.two->scalar->bits_exp, types.two->scalar->bits_man);
      }
    }
    else {
      sem_error_binary_operand(ir, "%");
    }
  } break;
  case Ir_Kind_or: {
    Type_Pair types = type_of_ir_binary(ir);
    if (types.one->kind == Type_Kind_scalar && types.two->kind == Type_Kind_scalar) {
      if (scalar_is_single(types.one->scalar) && scalar_is_single(types.one->scalar)) {
        I64 one = scalar_min(types.one->scalar);
        I64 two = scalar_min(types.two->scalar);
        result = type_int(one | two);
      }
      else {
        Scalar_Pair pair = scalar_pair_of_ir_binary(ir);
        Range one = scalar_limits(pair.one);
        Range two = scalar_limits(pair.two);
        I64   or_one = bits_or_range(one.lo, one.hi);
        I64   or_two = bits_or_range(two.lo, two.hi);
        Range range  = { .lo = 0, .hi = or_one | or_two };
        result = sem_scalar_reflow_binary(block, ir, range, types);
      }
    }
    else {
      sem_error_binary_operand(ir, "|");
    }
  } break;
  case Ir_Kind_xor: {
    sem_error_text(Diag_Code_unsupported_semantics, ir->loc,
                   "the bitwise xor operator");
  } break;
  case Ir_Kind_and: {
    sem_error_text(Diag_Code_unsupported_semantics, ir->loc,
                   "the bitwise and operator");
  } break;
  case Ir_Kind_logic_and: {
    Type* one = type_of_ir(ir->binary.one->binary.one);
    Type* two = type_of_ir(ir->binary.one->binary.two);
    if ((type_is_false(one)) || (two && type_is_false(two))) {
      result = sem.type_zero;
    }
    else if (type_is_true(one) && type_is_true(two)) {
      result = sem.type_one;
    }
    else {
      result = sem.type_zero_one;
    }
  } break;
  case Ir_Kind_logic_or: {
    Type* one = type_of_ir(ir->binary.one->binary.one);
    Type* two = type_of_ir(ir->binary.one->binary.two);
    if (type_is_true(one) || (two && type_is_true(two))) {
      result = sem.type_one;
    }
    else if (type_is_false(one) && type_is_false(two)) {
      result = sem.type_zero;
    }
    else {
      result = sem.type_zero_one;
    }
  } break;
  case Ir_Kind_eq: case Ir_Kind_ne:
  case Ir_Kind_lt: case Ir_Kind_le:
  case Ir_Kind_gt: case Ir_Kind_ge: {
    Type_Pair types = type_of_ir_binary(ir);
    if (type_kind_of_ir_binary_operands_equal(ir, Type_Kind_scalar)) {
      if (type_is_float(types.one) && type_is_float(types.two)) {
        result = type_float_full(types.one->scalar->bits_exp, types.two->scalar->bits_man);
      }
      Scalar_Pair pair = scalar_pair_of_ir_binary(ir);
      if (scalar_is_single(pair.one) && scalar_is_single(pair.two)) {
        I64 val = 0;
        if (type_is_float(types.one)) {
          I16 bits_exp = types.one->scalar->bits_exp;
          F64 x = sem_float_of_key(scalar_min(pair.one), bits_exp);
          F64 y = sem_float_of_key(scalar_min(pair.two), bits_exp);
          switch (ir->kind) {
          case Ir_Kind_eq: val = x == y; break;
          case Ir_Kind_ne: val = x != y; break;
          case Ir_Kind_lt: val = x <  y; break;
          case Ir_Kind_le: val = x <= y; break;
          case Ir_Kind_gt: val = x >  y; break;
          case Ir_Kind_ge: val = x >= y; break;
          default: break;
          }
        }
        else {
          I64 x = scalar_min(pair.one);
          I64 y = scalar_min(pair.two);
          switch (ir->kind) {
          case Ir_Kind_eq: val = x == y; break;
          case Ir_Kind_ne: val = x != y; break;
          case Ir_Kind_lt: val = x <  y; break;
          case Ir_Kind_le: val = x <= y; break;
          case Ir_Kind_gt: val = x >  y; break;
          case Ir_Kind_ge: val = x >= y; break;
          default: break;
          }
        }
        Range range = { .lo = val, .hi = val };
        result = sem_scalar_reflow_binary(block, ir, range, types);
      }
      else {
        Range range = { .lo = 0, .hi = 1 };
        result = sem_scalar_reflow_binary(block, ir, range, types);
      }
    }
    else {
      Cstr op = "comparison";
      switch (ir->kind) {
      case Ir_Kind_eq: op = "=="; break;
      case Ir_Kind_ne: op = "!="; break;
      case Ir_Kind_lt: op = "<";  break;
      case Ir_Kind_le: op = "<="; break;
      case Ir_Kind_gt: op = ">";  break;
      case Ir_Kind_ge: op = ">="; break;
      default: break;
      }
      sem_error_binary_operand(ir, op);
    }
  } break;
  case Ir_Kind_pos: {
    Type* one = type_of_ir(ir->unary);
    if (one->kind == Type_Kind_scalar) {
      result = one;
    }
    else {
      sem_error_unary_operand(ir, "+");
    }
  } break;
  case Ir_Kind_neg: {
    Type* one = type_of_ir(ir->unary);
    if (type_is_float(one)) {
      result = type_float_full(one->scalar->bits_exp, one->scalar->bits_man);
    }
    else if (one->kind == Type_Kind_scalar) {
      // TODO: overflow/underflow
      Range limits = scalar_limits(one->scalar);
      if (limits.lo == I64_MIN) {
        sem_error_unary_operand(ir, "-");
      }
      Type* unsized = type_range(-limits.hi, -limits.lo);
      if (has_flag(one->flag, Type_Flag_size_defined)) {
        result = type_size_defined(one->bits_size, unsized);
      }
      else {
        result = unsized;
      }
    }
    else {
      sem_error_unary_operand(ir, "-");
    }
  } break;
  case Ir_Kind_group: {
    Record* new_record  = arena_push_zero(sem.perm_arena, sizeof(Record));
    new_record->length  = ir->rec->length;
    new_record->names   = ir->rec->names;
    new_record->types   = arena_push(sem.perm_arena, new_record->length * sizeof(Type*));
    new_record->offsets = arena_push(sem.perm_arena, new_record->length * sizeof(I32));
    for (I32 i = 0; i < ir->rec->length; i++) {
      Type* type = type_of_ir(ir->rec->irs[i]);
      new_record->types[i] = type;
    }
    new_record->position_from_name   = ir->rec->position_from_name;

    result = type_record(new_record);
  } break;
  case Ir_Kind_record: {
    Record* new_record  = arena_push_zero(sem.perm_arena, sizeof(Record));
    new_record->length  = ir->rec->length;
    new_record->names   = ir->rec->names;
    new_record->types   = arena_push(sem.perm_arena, new_record->length * sizeof(Type*));
    new_record->offsets = arena_push(sem.perm_arena, new_record->length * sizeof(I32));
    for (I32 i = 0; i < ir->rec->length; i++) {
      Type* type = type_of_ir(ir->rec->irs[i]);
      if (type->kind == Type_Kind_type) {
        type = type->type;
      }
      new_record->types[i] = type;
    }
    new_record->position_from_name   = ir->rec->position_from_name;

    result = type_record(new_record);
  } break;
  case Ir_Kind_meet: {
    Type* type_one = type_of_ir(ir->binary.one);
    Type* type_two = type_of_ir(ir->binary.two);
    result = type_meet(type_one, type_two);
  } break;
  case Ir_Kind_span: {
    Type* unary = type_of_ir(ir->unary);
    Span* span = arena_push(sem.perm_arena, sizeof(Span));
    span->length = sem.type_len;
    if (unary->kind == Type_Kind_type) {
      unary = unary->type;
    }
    span->of_type = unary;
    result = type_span(span);
  } break;
  case Ir_Kind_array: {
    Type* one_type = type_of_ir(ir->binary.one);
    Type* two_type = type_of_ir(ir->binary.two);
    if (one_type->kind == Type_Kind_scalar) {
      if (scalar_is_single(one_type->scalar)) {
        I64 length = scalar_min(one_type->scalar);
        if (length < 0 || length > I32_MAX) {
          sem_error_type(Diag_Code_invalid_array_length, ir->loc, one_type);
        }
        Array* array = type_array_init(length);
        if (two_type->kind == Type_Kind_type) {
          two_type = two_type->type;
        }
        array->of_type = two_type;
        for (I32 i = 0; i < length; i++) {
          array->types[i] = two_type;
        }
        result = type_array(array);
      }
      else {
        sem_error_type(Diag_Code_invalid_array_length, ir->loc, one_type);
      }
    }
    else {
      sem_error_type(Diag_Code_invalid_array_length, ir->loc, one_type);
    }
  } break;
  case Ir_Kind_ptr_offset: {
    Type* of_type = type_of_ir(ir->binary.one);
    Type* at_type = type_of_ir(ir->binary.two);
    if (at_type->kind == Type_Kind_scalar) {
      if (of_type->kind == Type_Kind_ptr) {
        Type* declared = of_type->pointer->declared;
        Type* declared_of_type;
        if (declared->kind == Type_Kind_ptr) {
          declared_of_type = declared->pointer->declared;
        }
        else if (declared->kind == Type_Kind_array) {
          declared_of_type = declared->array->of_type;
        }
        else if (declared->kind == Type_Kind_span) {
          declared_of_type = declared->span->of_type;
        }
        else {
          sem_error_type(Diag_Code_invalid_field_base, ir->loc, declared);
        }
        Pointer* pointer = arena_push(sem.perm_arena, sizeof(Pointer));
        pointer->set = hash_set_init(sem.perm_arena, of_type->pointer->set.len);
        pointer->declared = declared_of_type;
        result = type_pointer(pointer);
      }
      else if (of_type->kind == Type_Kind_var) {
        Type* declared = sem_declare_resolve(of_type->var);
        Type* declared_of_type;
        if (declared->kind == Type_Kind_ptr) {
          declared_of_type = declared->pointer->declared;
        }
        else if (declared->kind == Type_Kind_array) {
          declared_of_type = declared->array->of_type;
        }
        else if (declared->kind == Type_Kind_span) {
          declared_of_type = declared->span->of_type;
        }
        else {
          sem_error_type(Diag_Code_invalid_field_base, ir->loc, declared);
        }
        Pointer* pointer = arena_push(sem.perm_arena, sizeof(Pointer));
        pointer->set = hash_set_init(sem.perm_arena, 1);
        pointer->declared = declared_of_type;
        result = type_pointer(pointer);
      }
      else if (of_type->kind == Type_Kind_array) {
        result = type_pointer_to(of_type->array->of_type);
      }
      else if (of_type->kind == Type_Kind_span) {
        result = type_pointer_to(of_type->span->of_type);
      }
      else {
        sem_error_operand(ir->loc, "[]", of_type);
      }
    }
    else {
      sem_error_operand(ir->loc, "[]", at_type);
    }
  } break;
  case Ir_Kind_position_offset: {
    Type* of_type = type_of_ir(ir->position.of);
    I64   at      = ir->position.at;
    if (of_type->kind == Type_Kind_ptr) {
      Pointer* ptr = of_type->pointer;
      Pointer* pointer = arena_push(sem.perm_arena, sizeof(Pointer));
      if (ptr->set.len > 0) {
        pointer->set = hash_set_init(sem.perm_arena, ptr->set.len);
        Cell* first_cell  = ptr->set.list[0];
        if (ptr->declared->kind != Type_Kind_record) {
          sem_error_operand(ir->loc, ".", of_type);
        }
        else {
          Cell* first_cell_field  = &first_cell->cells->base[at];
          pointer->declared = ptr->declared->record->types[at];
          hash_set_put(&pointer->set, first_cell_field);
          for (I32 i = 1; i < ptr->set.len; i++) {
            Cell* cell  = ptr->set.list[i];
            Cell* field_cell = &cell->cells->base[at];
            hash_set_put(&pointer->set, field_cell);
          }
        }
        result = type_pointer(pointer);
      }
      else {
        sem_error_operand(ir->loc, ".", of_type);
      }
    }
    else if (of_type->kind == Type_Kind_var) {
      Var* var = of_type->var;
      Type* declared = sem_declare_resolve(var);
      if (declared->kind != Type_Kind_record) {
        sem_error_operand(ir->loc, ".", of_type);
      }
      else {
        Pointer* pointer = arena_push(sem.perm_arena, sizeof(Pointer));
                 pointer->set = hash_set_init(sem.perm_arena, 1);
        Cell* cell = var->cell;
        Cell* cell_field  = &cell->cells->base[at];
        pointer->declared = declared->record->types[at];
        hash_set_put(&pointer->set, cell_field);
        result = type_pointer(pointer);
      }
    }
    else if (of_type->kind == Type_Kind_record) {
      if (at >= of_type->record->length) {
        sem_error_operand(ir->loc, ".", of_type);
      }
      else {
        result = of_type->record->types[at];
      }
    }
    else {
      sem_error_operand(ir->loc, ".", of_type);
    }
  } break;
  case Ir_Kind_name_offset: {
    result = sem_name_offset(block, ir);
  } break;
  case Ir_Kind_typeof_load: {
    Type* ptr_type = type_of_ir(ir->unary);
    if (ptr_type->kind == Type_Kind_ptr) {
      Pointer* ptr = ptr_type->pointer;
      result = ptr->declared;
    }
    else if (ptr_type->kind == Type_Kind_var) {
      Var* var = ptr_type->var;
      result = sem_declare_resolve(var);
    }
    else if (ptr_type->kind == Type_Kind_array) {
      if (ptr_type->array->length == 0) {
        sem_error_type(Diag_Code_invalid_dereference, ir->loc, ptr_type);
      }
      result = ptr_type->array->types[0];
    }
    else {
      sem_error_type(Diag_Code_invalid_dereference, ir->loc, ptr_type);
    }
  } break;
  case Ir_Kind_load: {
    Type* ptr_type = type_of_ir(ir->unary);
    if (ptr_type->kind == Type_Kind_ptr) {
      Pointer* ptr = ptr_type->pointer;
      Hash_Set set = ptr->set;
      if (set.len >= 1) {
        Cell* cell = set.list[0];
        result = type_of_cell_defined(block, cell, ptr->declared, ir->loc);
        for (I32 i = 1; i < set.len; i++) {
          cell = set.list[i];
          Type* type = type_of_cell_defined(block, cell, ptr->declared, ir->loc);
          result = type_join(result, type);
        }
      }
      else {
        result = ptr_type->pointer->declared;
      }
    }
    else if (ptr_type->kind == Type_Kind_var) {
      Var* var = ptr_type->var;
      Type* declared = sem_declare_resolve(var);
      result = type_of_cell_defined(block, var->cell, declared, ir->loc);
    }
    else if (ptr_type->kind == Type_Kind_array) {
      if (ptr_type->array->length == 0) {
        sem_error_type(Diag_Code_invalid_dereference, ir->loc, ptr_type);
      }
      result = ptr_type->array->types[0];
    }
    else {
      assert(0);
      sem_error_type(Diag_Code_invalid_dereference, ir->loc, ptr_type);
    }
  } break;
  case Ir_Kind_store: {
    Type* lhs = type_of_ir(ir->binary.one);
    Type* rhs = type_of_ir(ir->binary.two);
    if (lhs->kind == Type_Kind_ptr) {
      Pointer* ptr = lhs->pointer;
      Hash_Set set = ptr->set;
      if (set.len == 1) {
        Cell* cell = set.list[0];
        type_of_cell_put(block, &ir->binary.two, cell, ptr->declared, rhs);
      }
      else if (set.len > 1) {
        for (I32 i = 0; i < set.len; i++) {
          Cell* cell = set.list[i];
          type_of_cell_put(block, &ir->binary.two, cell, ptr->declared, rhs);
        }
      }
      else {
        Type* declared = lhs->pointer->declared;
        if (type_is_subtype(block, rhs, declared)) {
          type_auto_cast(block, &ir->binary.two, rhs, declared);
        }
        else {
          sem_error_type_mismatch(sem.current_ir->loc, declared, rhs);
        }
      }
    }
    else if (lhs->kind == Type_Kind_var) {
      Var* var = lhs->var;
      Type* declared = sem_declare_resolve(var);
      type_of_cell_put(block, &ir->binary.two, var->cell, declared, rhs);
    }
    else {
      assert(0);
      sem_error_type(Diag_Code_invalid_store, ir->loc, lhs);
    }
    result = rhs;
  } break;
  case Ir_Kind_ptr: {
    Type* type_unary = type_of_ir(ir->unary);

    if (type_unary->kind == Type_Kind_type) {
      result = type_pointer_to(type_unary->type);
    }
    else if (ir->unary->kind == Ir_Kind_typeof_load) {
      Type* ptr_type = type_of_ir(ir->unary->unary);
      result = ptr_type;
    }
    else {
      Cell* cell = arena_push_zero_type(sem.perm_arena, Cell, 1);
      cell->global = sem.current_fun->global;
      // TODO:
      // result = type_pointer_var(ir->var);
      sem_cell_at_block_put(block, cell, type_unary);
    }
  } break;
  case Ir_Kind_fun: {
    if (ir->fun->kind == Fun_Kind_macro) {
      Function* function = arena_push(sem.perm_arena, sizeof(Function));
                function->fun = ir->fun;
                function->foreign_name = sem.str_nil;
                function->foreign_id   = 0;
                function->arg = sem.type_none;
                function->ret = sem.type_none;
      // ir->fun->type = type_fun(function);
      result = type_function(function);
    }
    else {
      Fun* save_fun = sem.current_fun;
      result = sem_fun(ir->fun);
      sem.current_fun = save_fun;
    }
  } break;
  case Ir_Kind_call: {
    Type_Pair types = type_of_ir_binary(ir);
    Type* fun_type = types.one;
    Type* arg_type = types.two;
    if (fun_type == sem.fun_bits) {
      if (arg_type->kind == Type_Kind_scalar) {
        if (scalar_is_single(arg_type->scalar)) {
          I64 val = scalar_min(arg_type->scalar);
          if (0 <= val && val <= I16_MAX) {
            Type* type = &new(sem.types);
            type->kind = Type_Kind_none;
            type->flag = Type_Flag_size_defined;
            type->bits_size = val;
            type->bits_align = align_up(val, 8);
            type->value = 0;
            result = type_in_set(type);
          }
          else {
            sem_error_types(Diag_Code_call_argument_mismatch, ir->loc, 0, arg_type);
          }
        }
        else {
          sem_error_types(Diag_Code_call_argument_mismatch, ir->loc, 0, arg_type);
        }
      }
      else {
        sem_error_types(Diag_Code_call_argument_mismatch, ir->loc, 0, arg_type);
      }
    }
    else if (fun_type == sem.fun_float) {
      if (arg_type->kind == Type_Kind_record && arg_type->record->length == 2) {
        Type* exp_type  = arg_type->record->types[0];
        Type* mant_type = arg_type->record->types[1];
        if (exp_type->kind == Type_Kind_scalar && mant_type->kind == Type_Kind_scalar
         && scalar_is_single(exp_type->scalar) && scalar_is_single(mant_type->scalar)) {
          I64 exp  = scalar_min(exp_type->scalar);
          I64 mant = scalar_min(mant_type->scalar);
          if (0 < exp && exp < I16_MAX && 0 < mant && mant < I16_MAX) {
            result = type_float_full((I16)exp, (I16)mant);
          }
          else {
            sem_error_types(Diag_Code_call_argument_mismatch, ir->loc, 0, arg_type);
          }
        }
        else {
          sem_error_types(Diag_Code_call_argument_mismatch, ir->loc, 0, arg_type);
        }
      }
      else {
        sem_error_types(Diag_Code_call_argument_mismatch, ir->loc, 0, arg_type);
      }
    }
    else if (fun_type == sem.fun_len) {
      if (arg_type->kind == Type_Kind_record) {
        result = type_int(arg_type->record->length);
      }
      else if (arg_type->kind == Type_Kind_array) {
        result = type_int(arg_type->array->length);
      }
      else {
        sem_error_types(Diag_Code_call_argument_mismatch, ir->loc, 0, arg_type);
      }
    }
    else if (fun_type == sem.fun_foreign_c) {
      if (arg_type->kind == Type_Kind_array) {
        Array* array = arg_type->array;
        I32 length = array->length;
        if (array->of_type == sem.bytes_range) {
          C8* chars = arena_push(sem.perm_arena, length * sizeof(C8));
          for (I32 i = 0; i < length; i++) {
            Type* char_type = array->types[i];
            if (char_type->kind != Type_Kind_scalar || !scalar_is_single(char_type->scalar)) {
              sem_error_types(Diag_Code_call_argument_mismatch, ir->loc, 0, char_type);
            }
            I64 val = scalar_min(char_type->scalar);
            if (I8_MIN <= val && val <= I8_MAX) {
              chars[i] = (I8)val;
            }
            else {
              sem_error_types(Diag_Code_call_argument_mismatch, ir->loc, 0, char_type);
            }
          }
          Str* str = str_from_range(chars, chars+length);
          Type* type = &new(sem.types);
          type->kind = Type_Kind_none;
          type->str = str;
          result = type_in_set(type);
        }
        else {
          sem_error_types(Diag_Code_call_argument_mismatch, ir->loc, 0, arg_type);
        }
      }
      else {
        sem_error_types(Diag_Code_call_argument_mismatch, ir->loc, 0, arg_type);
      }
    }
    else if (fun_type == sem.fun_type_type) {
      if (arg_type->kind == Type_Kind_type) {
        arg_type = arg_type->type;
      }
      result = type_type(type_type(arg_type));
    }
    else if (fun_type->kind == Type_Kind_type) {
      result = type_cast(block, &ir->binary.two, arg_type, fun_type->type);
    }
    else if (fun_type->kind == Type_Kind_fun) {
      if (fun_type->function->fun->kind == Fun_Kind_macro) {
        Fun*   fun         = fun_type->function->fun;
        Block* entry_block = fun->blocks->base[0];
        Ir     macro_par   = *entry_block->irs->base[1];
        Fun*   save_fun    = sem.current_fun;

        *entry_block->irs->base[1] = *ir->binary.two;
        fun_type = sem_fun(fun);

        *entry_block->irs->base[1] = macro_par;
        sem.current_fun            = save_fun;

        result = fun_type->function->ret;
      }
      else {
        Function* fun = fun_type->function;
        if (type_is_subtype(block, arg_type, fun->arg)) {
          type_auto_cast(block, &ir->binary.two, arg_type, fun->arg);
          result = fun->ret;
        }
        else {
          sem_error_call_mismatch(ir->loc, fun->arg, arg_type);
        }
      }
    }
    else if (fun_type->kind == Type_Kind_record) {
      sem_error_text(Diag_Code_unsupported_semantics, ir->loc, "calling a record");
    }
    else if (fun_type->kind == Type_Kind_none) {
      if (fun_type->flag == Type_Flag_size_defined) { // NOTE: bits function
        if (arg_type->kind == Type_Kind_type) {
          arg_type = arg_type->type;
        }
        result = type_size_defined(fun_type->bits_size, arg_type);
      }
      else if (fun_type->str) {
        if (arg_type->kind == Type_Kind_fun) { // NOTE: foreign.c "c_name"
          result = type_function_foreign(arg_type->function, fun_type->str);
        }
        else {
          sem_error_types(Diag_Code_call_argument_mismatch, ir->loc, 0, arg_type);
        }
      }
      else {
        sem_error_operand(ir->loc, "()", fun_type);
      }
    }
    else {
      sem_error_operand(ir->loc, "function call", fun_type);
    }
  } break;
  case Ir_Kind_import: {
    result = sem_declare_resolve(ir->source->ir_var->var);
  } break;
  case Ir_Kind_use: {
    Type* base_type = type_of_ir(ir->unary);
    if (base_type->kind != Type_Kind_record && base_type->kind != Type_Kind_join_records) {
      sem_error_type(Diag_Code_invalid_field_base, ir->loc, base_type);
    }
    result = sem.type_none;
  } break;
  case Ir_Kind_maybe_using: {
    Str* name = ir->maybe_using.name;
    Ir* of = 0;
    for (Use* use = ir->maybe_using.uses; use; use = use->next) {
      Ir* ir_use = use->base;
      if (ir_use->kind == Ir_Kind_load) {
        Type* type_ptr = type_of_ir(ir_use->unary);
        Pointer* pointer = type_ptr->pointer;
        Type* declared = pointer->declared;
        if (type_has_field(declared, name)) {
          of = ir_use->unary;
          break;
        }
      }
      else if (ir_use->kind == Ir_Kind_import) {
        Type* type = sem_declare_resolve(ir_use->source->ir_var->var);
        if (type_has_field(type, name)) {
          of = ir_use->source->ir_var;
        }
      }
      else {
        Type* type = type_of_ir(ir_use);
        if (type_has_field(type, name)) {
          of = ir_use;
        }
      }
    }
    if (!of) {
      sem_error_name(Diag_Code_undefined_name, ir->loc, name);
    }
    ir->kind = Ir_Kind_name_offset;
    ir->name_offset.of = of;
    ir->name_offset.at = name;
    result = sem_name_offset(block, ir);
  } break;
  case Ir_Kind_run: {
    Type* type = type_of_ir(ir->unary);
    if (type_is_const(type)) {
      result = type;
    }
    else {
      sem_error_text(Diag_Code_unsupported_semantics, ir->loc, "TODO: #run on a non-constant expression");
    }
  } break;
  case Ir_Kind_range: {
    Type_Pair types = type_of_ir_binary(ir);
    if (type_is_int(types.one) && type_is_int(types.two)) {
      Scalar_Pair pair = scalar_pair_of_ir_binary(ir);
      I64 val_one = scalar_min(pair.one);
      I64 val_two = scalar_max(pair.two);
      if (val_one < val_two) {
        result = type_range(val_one, val_two);
      }
      else {
        sem_error_binary_operand(ir, "..");
      }
    }
    else {
      sem_error_binary_operand(ir, "..");
    }
  } break;
  default: {
    sem_error_text(Diag_Code_unsupported_semantics, ir->loc, "this expression");
  }
  }
  fa_add(block->sem_irs, ir);
  type_of_ir_put(ir, result);
  if (!result) {
    assert(0);
    sem_error_text(Diag_Code_unsupported_semantics, ir->loc, "this expression");
  }
  sem.current_ir = saved_ir;
  sem.current_loc = saved_loc;
}

void sem_block(Block* block) {
  Block* saved_block = sem.current_block;
  sem.current_block = block;
  for (I32 i = 0; i < block->irs->length; i++) {
    sem_ir(block, block->irs->base[i]);
  }
  if (block->state == Block_State_reachable) {
    if (block->kind == Block_Kind_branch) {
      Type* cond_type = type_of_ir(block->branch.cond);
      if (!cond_type || cond_type->kind != Type_Kind_scalar) {
        sem_error_type(Diag_Code_invalid_condition, block->branch.cond->loc, cond_type);
      }
      if (type_is_true(cond_type)) {
        block->branch.nez.to_block->state = Block_State_reachable;
        if (block->branch.eqz.to_block->state == Block_State_unknown) {
          block->branch.eqz.to_block->state = Block_State_unreachable;
        }
      }
      else if (type_is_false(cond_type)) {
        block->branch.eqz.to_block->state = Block_State_reachable;
        if (block->branch.nez.to_block->state == Block_State_unknown) {
          block->branch.nez.to_block->state = Block_State_unreachable;
        }
      }
      else {
        block->branch.nez.to_block->state = Block_State_reachable;
        block->branch.eqz.to_block->state = Block_State_reachable;
      }
    }
    else if (block->kind == Block_Kind_jump) {
      block->jump.to_block->state = Block_State_reachable;
    }
  }
  sem.current_block = saved_block;
}

void sem_worklist_push(Block* block) {
  if (!block->is_present_in_worklist) {
    block->is_present_in_worklist = true;
    fa_add(sem.current_fun->worklist, block);
  }
}

B8 sem_worklist_is_not_empty() {
  return sem.current_fun->worklist->length != 0;
}

Block* sem_worklist_pop(void) {
  Block* block = fa_pop(sem.current_fun->worklist);
  block->is_present_in_worklist = false;
  return block;
}

void sem_scc_block(Block* block);
I32 sem_scc_block_jump(Block* parent, Block* kid) {
  if (!kid->is_scc_visited) {
    sem_scc_block(kid);
    parent->low_sccid = min(parent->low_sccid, kid->low_sccid);
  }
  else if (kid->is_on_scc_stack) {
    parent->low_sccid = min(parent->low_sccid, kid->sccid);
  }
  return parent->low_sccid;
}

void sem_scc_block(Block* block) {
  I32 scc_stack_base = sem.scc_stack->length;

  block->is_scc_visited = true;
  I32 sccid = sem.sccid++;
  block->sccid = sccid;
  block->low_sccid = sccid;
  block->is_on_scc_stack = true;
  fa_add(sem.scc_stack, block);

  if (block->kind == Block_Kind_jump) {
    sccid = sem_scc_block_jump(block, block->jump.to_block);
  }
  else if (block->kind == Block_Kind_branch) {
    sccid = sem_scc_block_jump(block, block->branch.nez.to_block);
    sccid = sem_scc_block_jump(block, block->branch.eqz.to_block);
  }

  if (block->sccid == sccid) {
    for (I32 i = scc_stack_base + 1; i < sem.scc_stack->length; i++) {
      Block* key = sem.scc_stack->base[i];
      I32 j = i - 1;
      while (j >= scc_stack_base && sem.scc_stack->base[j]->rpo > key->rpo) {
        sem.scc_stack->base[j + 1] = sem.scc_stack->base[j];
        j--;
      }
      sem.scc_stack->base[j + 1] = key;
    }

    Block* pop_block;
    do {
      pop_block = fa_pop(sem.scc_stack);
      pop_block->is_on_scc_stack = false;
      pop_block->sccid = sccid;
      sem_worklist_push(pop_block);
      // printf("b%ld, sccid: %d\n", pop_block-sem.blocks.base, pop_block->sccid);
    } while (block != pop_block);
    sem_worklist_push(block);
    // printf("b%ld, sccid: %d\n", block-sem.blocks.base, block->sccid);
  }
}

void sem_block_preds_init(Block* block) {
  if (block->preds.base) return;

  block->preds.base = arena_push(sem.perm_arena, block->preds.length * sizeof(Block*));
  block->preds.length = 0;

  if (block->kind == Block_Kind_jump) {
    Block* to_block = block->jump.to_block;
    sem_block_preds_init(to_block);
    add(to_block->preds, block);
  }
  else if (block->kind == Block_Kind_branch) {
    {
      Block* to_block = block->branch.nez.to_block;
      sem_block_preds_init(to_block);
      add(to_block->preds, block);
    }
    {
      Block* to_block = block->branch.eqz.to_block;
      sem_block_preds_init(to_block);
      add(to_block->preds, block);
    }
  }
  if (block->preds.length == 0) {
    block->state = Block_State_unreachable;
  }
}

void sem_dfs_postorder(Block* block, Blocks* postorder) {
  if (block->is_dfs_visited) return;
  block->is_dfs_visited = true;
  if (block->kind == Block_Kind_jump) {
    sem_dfs_postorder(block->jump.to_block, postorder);
  }
  else if (block->kind == Block_Kind_branch) {
    sem_dfs_postorder(block->branch.nez.to_block, postorder);
    sem_dfs_postorder(block->branch.eqz.to_block, postorder);
  }
  fa_add(postorder, block);
}

Blocks* sem_cfg_rpo(Blocks* blocks) {
  I32 n = blocks->length;
  Blocks* postorder = arena_push(sem.temp_arena, sizeof(Blocks) + n*sizeof(Block*));
  postorder->length = 0;
  sem_dfs_postorder(blocks->base[0], postorder);

  Blocks* rpo = arena_push(sem.temp_arena, sizeof(Blocks) + postorder->length*sizeof(Block*));
  rpo->length = 0;
  for (I32 i = postorder->length-1; i >= 0; i--) {
    Block* block = postorder->base[i];
    block->rpo = rpo->length;
    fa_add(rpo, block);
  }
  return rpo;
}

Block* sem_dom_intersect(Block* one, Block* two) {
  while (one != two) {
    while (one->rpo > two->rpo) one = one->idom;
    while (two->rpo > one->rpo) two = two->idom;
  }
  return one;
}

void sem_cfg_doms(Blocks* blocks, Blocks* rpo) {
  for (I32 i = 0; i < blocks->length; i++) {
    blocks->base[i]->idom = 0;
  }
  Block* entry = rpo->base[0];
  entry->idom = entry;
  B8 changed = true;
  while (changed) {
    changed = false;
    for (I32 i = 1; i < rpo->length; i++) {
      Block* block = rpo->base[i];
      Block* new_idom = 0;
      for (I32 p = 0; p < block->preds.length; p++) {
        Block* pred = block->preds.base[p];
        if (pred->idom) {
          if (new_idom) {
            new_idom = sem_dom_intersect(new_idom, pred);
          }
          else {
            new_idom = pred;
          }
        }
      }
      if (new_idom && block->idom != new_idom) {
        block->idom = new_idom;
        changed = true;
      }
    }
  }
}

B8 sem_dominates(Block* one, Block* two) {
  for (;;) {
    if (two == one) return true;
    if (!two->idom || two->idom == two) return false;
    two = two->idom;
  }
}

Type* sem_fun(Fun* fun) {
  sem.current_fun = fun;
  Type* fun_type = type_of_fun(fun);
  if (fun_type) return fun_type;
  fun->worklist = arena_push(sem.temp_arena, sizeof(Blocks) + sizeof(Block*)*fun->blocks->length);
  fun->worklist->length = 0;
  printf("fun: %s\n", fun->name->base);

  for (I32 b = 0; b < fun->blocks->length; b++) {
    Block* block = fun->blocks->base[b];
    sem_block_preds_init(block);
  }

  Blocks*  rpo = sem_cfg_rpo(fun->blocks);
                 sem_cfg_doms(fun->blocks, rpo);
  for (I32 b = 0; b < fun->blocks->length; b++) {
    Block* block = fun->blocks->base[b];
    for (I32 p = 0; p < block->preds.length; p++) {
      Block* pred = block->preds.base[p];
      if (sem_dominates(block, pred)) {
        block->is_loop_head = true;
      }
    }
  }

  Block* entry_block = fun->blocks->base[0];
  sem_scc_block(entry_block);
  entry_block->state = Block_State_reachable;

  if (fun->kind != Fun_Kind_macro) {
    sem_declare_resolve(fun->arg_var->var);
  }

  while (sem_worklist_is_not_empty()) {
    Block* block = sem_worklist_pop();
    if (block->is_loop_head) {
      printf(" *b%ld, scc: %d\n", block-sem.blocks.base, block->sccid);
    }
    else {
      printf("  b%ld, scc: %d\n", block-sem.blocks.base, block->sccid);
    }
    sem_block(block);
  }
  Function* function = arena_push(sem.perm_arena, sizeof(Function));
            function->foreign_name = sem.str_nil;
            function->foreign_id   = 0;
            function->fun = fun;
            function->arg = fun->arg_var->var->declared;
            function->ret = type_of_cell(fun->ret_block, fun->ret_ir->var->cell, fun->ret_ir->var->declared);

  if (function->ret->kind == Type_Kind_type) {
    function->ret = function->ret->type;
  }

  if (fun->ret_ir->var->kind != Var_Kind_declared) {
    fun->ret_ir->var->declared = function->ret;
    type_of_ir(fun->ret_ir);
  }
  fun->type = type_function(function);

  {
    Type* type = function->ret;
    Var* var = fun->ret_ir->var;
    var->declared = type;
    sem_var_kind(var);
    sem_record_declare_fields(var->cell, type);
  }

  {
    Type* type = function->arg;
    Var*  var  = fun->arg_var->var;
          var->declared = type;
    sem_var_kind(var);
    sem_record_declare_fields(var->cell, type);
  }

  arena_release_mark(sem.temp_arena, fun->worklist);
  printf("end: %s\n", fun->name->base);
  return fun->type;
}

void sem_funs(Arena* arena, Fun_Pool funs, Diags* diags) {
  if (setjmp(sem.fatal) != 0) {
    sem.fatal_ready = false;
    return;
  }
  sem.fatal_ready = true;

  fa_init(arena, sem.scc_stack, sem.blocks.length);
  for (I32 f = 0; f < funs.length; f++) {
    Fun* fun = &funs.base[f];
    if (fun->kind != Fun_Kind_macro) {
      sem_fun(fun);
    }
  }
  sem.fatal_ready = false;
  arena_free(sem.temp_arena);
}



Ir* sem_ast(Ast* ast) {
  Loc saved_loc = sem.ast_loc;
  sem.ast_loc = ast->loc;
  assert(ast->loc.source);
  Ir* result = 0;
  switch (ast->kind) {
  case Ast_Kind_error: {
    sem.ast_loc = saved_loc;
    return 0;
  } break;
  case Ast_Kind_use: {
    assert(0);
  } break;
  case Ast_Kind_int: {
    I64 i64 = i64_from_loc(ast->loc);
    result = sem_push_int(i64);
  } break;
  case Ast_Kind_float: {
    F64 f64 = f64_from_loc(ast->loc);
    result = sem_push_float(f64);
  } break;
  case Ast_Kind_str: {
    Str_View sv = str_view_from_loc(ast->loc);
    sv.base   += 1;
    sv.length -= 2;
    Str* str = str_from_str_view(sv);
    result = sem_push_str(str);
  } break;
  case Ast_Kind_name: {
    Str* str = str_from_loc(ast->loc);
    Sym* sym = sem_sym_get(str);
    if (sym) {
      if (sym->kind == Sym_Kind_variable) {
        result = sem_push_load(sym->ir);
      }
      else if (sym->kind == Sym_Kind_parameter) {
        result = sym->ir;
      }
      else if (sym->kind == Sym_Kind_constant) {
        result = sym->ir;
      }
      else if (sym->kind == Sym_Kind_field) {
        if (!sym->ir) {
          sym->ir = sem_ast(sym->ast);
        }
        result = sym->ir;
      }
      else {
        sem_error_name(Diag_Code_undefined_name, ast->loc, str);
      }
    }
    else {
      Ir* maybe = sem_push_maybe_using(str, sem.uses);
      result = sem_push_load(maybe);
    }
  } break;
  case Ast_Kind_import: {
    result = sem_push_import(ast->source);
  } break;
  case Ast_Kind_dot: {
    Ir* lhs = sem_ast(ast->binary.lhs);
    if (ast->binary.rhs->kind == Ast_Kind_name) {
      Str* str = str_from_loc(ast->binary.rhs->loc);
      if (lhs->kind == Ir_Kind_load || lhs->kind == Ir_Kind_typeof_load) {
        lhs->kind = Ir_Kind_name_offset;
        lhs->name_offset.of = lhs->unary;
        lhs->name_offset.at = str;
        result = sem_push_load(lhs);
      }
      else {
        result = sem_push_name_offset(lhs, str);
      }
    }
    else if (ast->binary.rhs->kind == Ast_Kind_int) {
      I64 i64 = i64_from_loc(ast->binary.rhs->loc);
      if (lhs->kind == Ir_Kind_load || lhs->kind == Ir_Kind_typeof_load) {
        lhs->kind = Ir_Kind_position_offset;
        lhs->position.of = lhs->unary;
        lhs->position.at = i64;
        result = sem_push_load(lhs);
      }
      else {
        result = sem_push_position_offset(lhs, i64);
      }
    }
    else {
      sem_error_simple(Diag_Code_invalid_field_access, ast->binary.rhs->loc);
    }
  } break;
  case Ast_Kind_assign: {
    Ir* rhs = sem_ast(ast->binary.rhs);
    sem_assign(ast->binary.lhs, rhs);
  } break;
  case Ast_Kind_group: {
    sem_scope_enter(ast->binary.lhs);
    sem_ast(ast->binary.rhs);

    Hash_Map* scope = sem_scope_leave();
    Rec* rec = sem_record_new(scope->len);
    for (I32 j = 0; j < scope->len; j++) {
      Str* str = scope->list[j];
      Sym* sym = hash_map_get(*scope, str);
      rec->names[j] = str;
      rec->irs[j]   = sem_push_load(sym->ir);
      hash_map_put_i32(&rec->position_from_name, str, j);
    }

    result = sem_push_group(rec);
  } break;
  case Ast_Kind_record: {
    Rec* rec = sem_record_new(ast->list->length);
    Hash_Map* scope = sem_record_enter(ast->list);

    for (I32 i = 0; i < ast->list->length; i++) {
      Ast* field_node = ast->list->base[i];
      if (field_node->kind == Ast_Kind_declare) {
        Str* str = str_from_loc(field_node->declare.lhs);
        Sym* sym = hash_map_get(*scope, str);
        if (!sym->ir) {
          sym->ir = sem_ast(field_node->declare.rhs);
        }
        hash_map_put_i32(&rec->position_from_name, str, i);
        rec->names[i] = str;
        rec->irs[i]   = sym->ir;
      }
      else {
        Ir* ir = sem_ast(field_node);
        rec->irs[i] = ir;
      }
    }

    sem_scope_leave();
    result = sem_push_record(rec);
  } break;

  case Ast_Kind_declare: {
    Rec* record = sem_record_new(1);
    Str* str = str_from_loc(ast->declare.lhs);
    Ir* ir = sem_ast(ast->declare.rhs);
    hash_map_put_i32(&record->position_from_name, str, 0);
    record->names[0] = str;
    record->irs[0]   = ir;
    result = sem_push_record(record);
  } break;

  case Ast_Kind_scope: {
    sem_scope_enter(ast);
  } break;
  case Ast_Kind_block_value: {
    sem_scope_enter(ast->binary.lhs);

    Var* block_var = sem_var_new();
    block_var->name = str_from_cstr("__block");
    Ir* block_ir = sem_push_var(block_var);
    sem_push_binary(Ir_Kind_store, block_ir, sem.irid_none);

    sem_ast(ast->binary.rhs);
    result = sem_push_load(block_ir);

    sem_scope_leave();
    // arena_release_mark(sem.temp_block_arena, sem.unresolved_breaks);
  } break;
  case Ast_Kind_block: {
    sem_scope_enter(ast->binary.lhs);
    sem_ast(ast->binary.rhs);
    sem_scope_leave();
  } break;
  case Ast_Kind_list: {
    for (I32 i = 0; i < ast->list->length; i++) {
      Ast* node = ast->list->base[i];
      sem_ast(node);
    }
  } break;
  case Ast_Kind_ptr: {
    Ir* unary = sem_ast(ast->unary);

    if (unary->kind == Ir_Kind_load) {
      unary->kind = Ir_Kind_typeof_load;
    }

    result = sem_push_unary(Ir_Kind_ptr, unary);
  } break;
  case Ast_Kind_subscript: {
    Ir* rhs = sem_ast(ast->binary.rhs);
    Ir* lhs = sem_ast(ast->binary.lhs);
    if (lhs->kind == Ir_Kind_load || lhs->kind == Ir_Kind_typeof_load) {
      Ir* ptr_loaded = lhs->unary;
      sem_pop();
      Ir* offset = sem_push_binary(Ir_Kind_ptr_offset, ptr_loaded, rhs);
      result = sem_push_unary(Ir_Kind_load, offset);
    }
    else {
      Var* var = sem_var_new();
           var->kind   = Var_Kind_none;
           var->state  = Var_State_unresolved;
           var->name   = sem.str_anon;
           var->declared_ir = lhs;
      Ir* ir_var = sem_push_var(var);
      sem_push_binary(Ir_Kind_store, ir_var, lhs);
      Ir* offset = sem_push_binary(Ir_Kind_ptr_offset, ir_var, rhs);
      result = sem_push_unary(Ir_Kind_load, offset);
    }
  } break;
  case Ast_Kind_pre_inc: {
    Ir* before = sem_ast(ast->unary);
    Ir* one    = sem_push_int(1);
    Ir* after  = sem_push_binary(Ir_Kind_add, before, one);
    sem_assign(ast->unary, after);
    result = after;
  } break;
  case Ast_Kind_pre_dec: {
    Ir* before = sem_ast(ast->unary);
    Ir* one    = sem_push_int(1);
    Ir* after  = sem_push_binary(Ir_Kind_sub, before, one);
    sem_assign(ast->unary, after);
    result = after;
  } break;
  case Ast_Kind_suf_inc: {
    Ir* before = sem_ast(ast->unary);
    Ir* one    = sem_push_int(1);
    Ir* after  = sem_push_binary(Ir_Kind_add, before, one);
    sem_assign(ast->unary, after);
    result = before;
  } break;
  case Ast_Kind_suf_dec: {
    Ir* before = sem_ast(ast->unary);
    Ir* one    = sem_push_int(1);
    Ir* after  = sem_push_binary(Ir_Kind_sub, before, one);
    sem_assign(ast->unary, after);
    result = before;
  } break;
  case Ast_Kind_span:
  case Ast_Kind_load:
  case Ast_Kind_pos: case Ast_Kind_neg:
  {
    Ir* unary = sem_ast(ast->unary);
    result = sem_push_unary((Ir_Kind)ast->kind | Ir_Flag_unary, unary);
  } break;
  case Ast_Kind_run: {
    sem_builtin_enter();
    Ir* unary = sem_ast(ast->unary);
    result = sem_push_unary((Ir_Kind)ast->kind | Ir_Flag_unary, unary);
    sem_builtin_leave();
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
    Ir* lhs = sem_ast(ast->binary.lhs);
    Ir* rhs = sem_ast(ast->binary.rhs);
    result = sem_push_binary((Ir_Kind)ast->kind | Ir_Flag_binary, lhs, rhs);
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
    Var* or_var = sem_var_new();
    or_var->name = str_from_cstr("__or_result");
    Ir* or_var_ir = sem_push_var(or_var);
    Ir* false_value = sem_push_int(0);
    Ir* true_value = sem_push_int(1);
    or_var->declared_ir = sem_push_binary(Ir_Kind_range, false_value, true_value);

    Ast* lhs = ast->binary.lhs;
    Ir* lhs_ir = sem_ast(lhs);
    Ast* rhs = ast->binary.rhs;
    Block* lhs_branch_from_block = sem_block_branch(lhs_ir);

    Block* true_block = sem_block_new();
    sem_block_link_jump_to_block(&lhs_branch_from_block->branch.nez, true_block);
    sem_push_binary(Ir_Kind_store, or_var_ir, true_value);

    Block* jump_from_true_block = sem_block_jump();
    Block* lhs_eqz_block = sem_block_new();
    sem_block_link_jump_to_block(&lhs_branch_from_block->branch.eqz, lhs_eqz_block);


    Ir* rhs_ir = sem_ast(rhs);
    Block* rhs_branch_from_block = sem_block_branch(rhs_ir);
    sem_block_link_jump_to_block(&rhs_branch_from_block->branch.nez, true_block);

    Block* false_block = sem_block_new();
    sem_block_link_jump_to_block(&rhs_branch_from_block->branch.eqz, false_block);
    sem_push_binary(Ir_Kind_store, or_var_ir, false_value);

    Block* jump_from_false_block = sem_block_jump();
    Block* merge_block = sem_block_new();
    sem_block_link_jump_to_block(&jump_from_true_block->jump,  merge_block);
    sem_block_link_jump_to_block(&jump_from_false_block->jump, merge_block);

    // NOTE: logic_or takes 3 operands.
    // To avoid allocation for the third operand 3 Ir are created.
    // logic ir is not attached to any block
    Ir* value = sem_push_unary(Ir_Kind_load, or_var_ir);
    Ir* logic = &new(sem.irs);
    logic->binary.one = lhs_ir;
    logic->binary.two = rhs_ir;
    result = sem_push_binary(Ir_Kind_logic_or, logic, value);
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
    Var* and_var = sem_var_new();
    and_var->name = str_from_cstr("__and_result");
    Ir* and_var_ir = sem_push_var(and_var);
    Ir* false_value = sem_push_int(0);
    Ir* true_value = sem_push_int(1);
    and_var->declared_ir = sem_push_binary(Ir_Kind_range, false_value, true_value);

    Ast* lhs = ast->binary.lhs;
    Ast* rhs = ast->binary.rhs;

    Ir* lhs_ir = sem_ast(lhs);
    Block* lhs_branch_from_block = sem_block_branch(lhs_ir);

    Block* rhs_block = sem_block_new();
    sem_block_link_jump_to_block(&lhs_branch_from_block->branch.nez, rhs_block);

    Ir* rhs_ir = sem_ast(rhs);
    Block* rhs_branch_from_block = sem_block_branch(rhs_ir);
    Block* true_block = sem_block_new();
    sem_push_binary(Ir_Kind_store, and_var_ir, true_value);
    sem_block_link_jump_to_block(&rhs_branch_from_block->branch.nez, true_block);
    Block* jump_from_true_block = sem_block_jump();

    Block* false_block = sem_block_new();
    sem_block_link_jump_to_block(&lhs_branch_from_block->branch.eqz, false_block);
    sem_block_link_jump_to_block(&rhs_branch_from_block->branch.eqz, false_block);
    sem_push_binary(Ir_Kind_store, and_var_ir, false_value);
    Block* jump_from_false_block = sem_block_jump();

    Block* merge_block = sem_block_new();
    sem_block_link_jump_to_block(&jump_from_true_block->jump,  merge_block);
    sem_block_link_jump_to_block(&jump_from_false_block->jump, merge_block);

    // NOTE: logic_and takes 3 operands.
    // To avoid allocation for the third operand 3 Ir are created.
    // logic ir is not attached to any block
    Ir* value = sem_push_unary(Ir_Kind_load, and_var_ir);
    Ir* logic = &new(sem.irs);
    logic->binary.one = lhs_ir;
    logic->binary.two = rhs_ir;
    result = sem_push_binary(Ir_Kind_logic_and, logic, value);
  } break;
  case Ast_Kind_if: {
    Ast* cond = ast->binary.lhs;
    Ast* then = ast->binary.rhs;
    Ir* cond_ir = sem_ast(cond);
    Block* branch_from_block = sem_block_branch(cond_ir);
    Block* nez_block = sem_block_new();
    sem_block_link_jump_to_block(&branch_from_block->branch.nez, nez_block);
    sem_ast(then);
    Block* jump_from_block = sem_block_jump();
    Block* eqz_block = sem_block_new();
    sem_block_link_jump_to_block(&jump_from_block->jump, eqz_block);
    sem_block_link_jump_to_block(&branch_from_block->branch.eqz, eqz_block);
  } break;
  case Ast_Kind_else: {
    Ast* cond = ast->binary.lhs->binary.lhs;
    Ast* then_node = ast->binary.lhs->binary.rhs;
    Ast* else_node = ast->binary.rhs;
    Block* top_block = sem_block_top();
    Ir* cond_ir = sem_ast(cond);
    Block* branch_from_block = sem_block_branch(cond_ir);
    Block* nez_block = sem_block_new();
    sem_block_link_jump_to_block(&branch_from_block->branch.nez, nez_block);
    sem_ast(then_node);
    Block* jump_from_nez = sem_block_jump();
    Block* eqz_block = sem_block_new();
    printf("branch:    b%li\n", branch_from_block - sem.blocks.base);
    printf("eqz_block: b%li\n", eqz_block - sem.blocks.base);
    sem_block_link_jump_to_block(&branch_from_block->branch.eqz, eqz_block);
    sem_ast(else_node);
    Block* jump_from_eqz = sem_block_jump();
    Block* merge_block = sem_block_new();
    sem_block_link_jump_to_block(&jump_from_eqz->jump, merge_block);
    sem_block_link_jump_to_block(&jump_from_nez->jump, merge_block);
  } break;
  case Ast_Kind_if_value: {
    sem_error_text(Diag_Code_unsupported_construct, ast->loc, "an if expression used as a value");
  } break;

  case Ast_Kind_else_value: {
    Var* else_var = sem_var_new();
    else_var->name = str_from_cstr("__else");
    Ir* else_ir = sem_push_var(else_var);
    sem_push_binary(Ir_Kind_store, else_ir, sem.irid_none);

    Ast* cond = ast->binary.lhs->binary.lhs;
    Ast* then_node = ast->binary.lhs->binary.rhs;
    Ast* else_node = ast->binary.rhs;
    Ir* cond_ir = sem_ast(cond);
    Block* branch_from_block = sem_block_branch(cond_ir);
    Block* nez_block = sem_block_new();
    sem_block_link_jump_to_block(&branch_from_block->branch.nez, nez_block);
    Ir* if_value = sem_ast(then_node);
    sem_push_binary(Ir_Kind_store, else_ir, if_value);
    Block* jump_from_nez = sem_block_jump();
    Block* eqz_block = sem_block_new();
    sem_block_link_jump_to_block(&branch_from_block->branch.eqz, eqz_block);
    Ir* else_value = sem_ast(else_node);
    sem_push_binary(Ir_Kind_store, else_ir, else_value);
    Block* jump_from_eqz = sem_block_jump();
    Block* merge_block = sem_block_new();
    sem_block_link_jump_to_block(&jump_from_eqz->jump, merge_block);
    sem_block_link_jump_to_block(&jump_from_nez->jump, merge_block);

    result = sem_push_unary(Ir_Kind_load, else_ir);
  } break;

  case Ast_Kind_while: {
    Ast* cond = ast->binary.lhs;
    Ast* then = ast->binary.rhs;
    Block* while_entry    = sem_block_jump();
    Block* while_header   = sem_block_new();
    sem_block_link_jump_to_block(&while_entry->jump, while_header);
    Ir* cond_ir = sem_ast(cond);
    Block* branch_from_header = sem_block_branch(cond_ir);
    Block* body_entry         = sem_block_new(); // not equal zero
    sem_block_link_jump_to_block(&branch_from_header->branch.nez, body_entry);
                                sem_ast(then);
    Block* jump_from_body_to_header = sem_block_jump();
    sem_block_link_jump_to_block(&jump_from_body_to_header->jump, while_header);
    Block* while_exit           = sem_block_new(); // equal zero
    sem_block_link_jump_to_block(&branch_from_header->branch.eqz, while_exit);
  } break;
  case Ast_Kind_for: {
    Ast* lhs = ast->binary.lhs;
    Ast* rhs = ast->binary.rhs;
    Ast* min = 0;
    Ast* max = 0;
    Hash_Map* scope = hash_map_new(sem.perm_arena, 1);
    add(sem.scope_stack, scope);
    Var* var = sem_var_new();
    Sym* sym = &new(sem.syms);
    sym->kind = Sym_Kind_variable;
    sym->loc = lhs->loc;
    sym->ir = sem_push_var(var);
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
      var->name = sem.str_iter;
    }
    sem_sym_put(var->name, sym);
    {
      Ir* ir_min = min ? sem_ast(min) : sem_push_int(0);
      sem_fun_temp();
      Ir* ir_max = sem_ast(max);
      Ir* range = sem_push_binary(Ir_Kind_range, ir_min, ir_max);
      var->blocks = sem_fun_temp_end();
      var->declared_ir = range;
      var->kind = Var_Kind_declared;
      sem_push_binary(Ir_Kind_store, sym->ir, ir_min);
    }

    Block* for_entry    = sem_block_jump();
    Block* for_header   = sem_block_new();
    sem_block_link_jump_to_block(&for_entry->jump, for_header);
    Ir* ir_max = sem_ast(max);
    Ir* load_var = sem_push_unary(Ir_Kind_load, sym->ir);
    Ir* cond_ir = sem_push_binary(Ir_Kind_lt, load_var, ir_max);
    Block* branch_from_header = sem_block_branch(cond_ir);
    Block* body_entry         = sem_block_new(); // not equal zero
    sem_block_link_jump_to_block(&branch_from_header->branch.nez, body_entry);
                                sem_ast(rhs);
    Ir* load_var_prev = sem_push_unary(Ir_Kind_load, sym->ir);
    Ir* ir_one        = sem_push_int(1);
    Ir* ir_increment = sem_push_binary(Ir_Kind_add, load_var_prev, ir_one);
    sem_push_binary(Ir_Kind_store, sym->ir, ir_increment);
    Block* jump_from_body_to_header = sem_block_jump();
    sem_block_link_jump_to_block(&jump_from_body_to_header->jump, for_header);
    Block* for_exit           = sem_block_new(); // equal zero
    sem_block_link_jump_to_block(&branch_from_header->branch.eqz, for_exit);

    sem_scope_leave();
  } break;
  case Ast_Kind_fun: {
    Fun* fun = sem_fun_enter();
    Var* arg_var = sem_var_new();
    fun->name = sem.str_anon;
    Hash_Map scope;
    {
      Ast* lhs = ast->binary.lhs->binary.lhs;
      if (lhs->kind == Ast_Kind_record) {
        scope = hash_map_init(sem.perm_arena, lhs->list->length);
        add(sem.scope_stack, &scope);
        arg_var->name = str_from_cstr("__arg");
        fun->arg_var = sem_push_arg(arg_var);
        sem_var_declare(arg_var, lhs);
        Rec* rec = fun->arg_var->var->declared_ir->rec;
        for (I32 i = 0; i < rec->length; i++) {
          Str* name = rec->names[i];
          Sym* sym = arena_push_zero(sem.perm_arena, sizeof(Sym));
          sym->kind = Sym_Kind_variable;
          sym->loc = fun->arg_var->loc;
          sym->ir = sem_push_position_offset(fun->arg_var, i);
          sem_sym_put(name, sym);
        }

      }
      else if (lhs->kind == Ast_Kind_declare) {
        scope = hash_map_init(sem.perm_arena, 1);
        add(sem.scope_stack, &scope);
        arg_var->name = str_from_loc(lhs->declare.lhs);
        Sym* sym = arena_push_zero(sem.perm_arena, sizeof(Sym));
        sym->kind = Sym_Kind_variable;
        sym->ast = lhs->declare.rhs;
        sym->loc = lhs->loc;
        sym->ir = sem_push_arg(arg_var);
        fun->arg_var = sym->ir;
        sem_var_declare(arg_var, lhs->declare.rhs);
        sem_sym_put(arg_var->name, sym);
      }
      else if (lhs->kind == Ast_Kind_name) {
        scope = hash_map_init(sem.perm_arena, 1);
        add(sem.scope_stack, &scope);
        arg_var->name = str_from_loc(lhs->loc);
        Sym* sym = arena_push_zero(sem.perm_arena, sizeof(Sym));
        sym->kind = Sym_Kind_parameter;
        sym->loc = lhs->loc;
        sym->ir   = sem_push_macro_par();
        fun->arg_var = sym->ir;
        fun->kind = Fun_Kind_macro;
        sem_sym_put(arg_var->name, sym);
      }
      else {
        sem_error_text(Diag_Code_invalid_function_parameter, lhs->loc, "a function parameter must be a record");
      }
    }
    if (ast->binary.rhs) {
      sem_var_declare(fun->ret_ir->var, ast->binary.lhs->binary.rhs);
      Ir* ir_rhs = sem_ast(ast->binary.rhs);
      if (ir_rhs) {
        sem_push_binary(Ir_Kind_store, fun->ret_ir, ir_rhs);
      }
    }
    else {
      Ir* ir_rhs = sem_ast(ast->binary.lhs->binary.rhs);
      if (ir_rhs) {
        sem_push_binary(Ir_Kind_store, fun->ret_ir, ir_rhs);
      }
    }

    sem_fun_leave();
    sem_scope_leave();
    result = sem_push_fun(fun);
  } break;
  case Ast_Kind_return: {
    Fun* fun = sem_fun_top();
    Ir* none = sem.irid_none;
    result = sem_push_binary(Ir_Kind_store, fun->ret_ir, none);
    sem_block_return();
  } break;
  case Ast_Kind_return_value: {
    Fun* fun = sem_fun_top();
    Ir* ret = sem_ast(ast->unary);
    result = sem_push_binary(Ir_Kind_store, fun->ret_ir, ret);
    sem_block_return();
  } break;
  case Ast_Kind_break: case Ast_Kind_break_value:
    sem_error_text(Diag_Code_unsupported_construct, ast->loc, "break");
    break;
  case Ast_Kind_none: {
    sem_error_text(Diag_Code_unsupported_construct, ast->loc, "an empty expression");
  } break;
  }
  sem.ast_loc = saved_loc;
  return result;
}

Fun_Pool sem_ast_root(Sources* sources, Arena* arena, Ast* ast) {
  Arena* temp_block_arena = arena_init(arena->capacity);
  Arena* temp_var_arena   = arena_init(arena->capacity);
  Arena* temp_ir_arena    = arena_init(arena->capacity);
  sem.perm_arena       = arena;
  sem.temp_block_arena = temp_block_arena;
  sem.temp_var_arena   = temp_var_arena;
  sem.temp_ir_arena    = temp_ir_arena;
  sem.diags = &sources->diags;

  {
    sem.str_count = (&sem.str_end - &sem.str_begin - 1);
    I32 char_count = sem.str_count * 32;
    str_init(sources->char_count + char_count, sources->str_count + sem.str_count);
  }

  sem.str_nil  = str_from_cstr("");
  sem.str_anon = str_from_cstr("__anon");
  sem.str_iter = str_from_cstr("__iter");

  {
    sem.irid_count = (&sem.irid_end - &sem.irid_begin - 1);
    sem.builtins = hash_map_init(sem.perm_arena, sem.irid_count);
  }

  sem.funs        = pool(sem.perm_arena, Fun,      sources->ast_count);
  sem.funs_temp   = pool(sem.perm_arena, Fun,      sources->ast_count);
  sem.syms        = pool(sem.perm_arena, Sym,      sources->ast_count);
  sem.vars        = pool(sem.perm_arena, Var,      sources->ast_count);
  sem.blocks      = pool(sem.perm_arena, Block,    sources->ast_count);
  sem.irs         = pool(sem.perm_arena, Ir,       3*sources->ast_count + sem.irid_count);
  sem.records     = pool(sem.perm_arena, Rec,      sources->ast_count);
  sem.fun_stack   = pool(sem.temp_block_arena, Fun_Ref,      sources->ast_count);
  sem.scope_stack = pool(sem.temp_block_arena, Hash_Map_Ref, sources->ast_count);
  sem.uses        = 0;

  {
    sem.irid_len = &new(sem.irs);
    sem.irid_len->kind = Ir_Kind_len;
    sem.str_len = str_from_cstr("len");
    Sym* sym = arena_push_zero(sem.perm_arena, sizeof(Sym));
    sym->kind = Sym_Kind_constant;
    sym->ir = sem.irid_len;
    hash_map_put(&sem.builtins, sem.str_len, sym);
  }

  {
    sem.irid_bits = &new(sem.irs);
    sem.irid_bits->kind = Ir_Kind_bits;
    sem.str_bits = str_from_cstr("bits");
    Sym* sym = arena_push_zero(sem.perm_arena, sizeof(Sym));
    sym->kind = Sym_Kind_constant;
    sym->ir = sem.irid_bits;
    hash_map_put(&sem.builtins, sem.str_bits, sym);
  }

  {
    sem.irid_type = &new(sem.irs);
    sem.irid_type->kind = Ir_Kind_type;
    sem.str_type = str_from_cstr("type");
    Sym* sym = arena_push_zero(sem.perm_arena, sizeof(Sym));
    sym->kind = Sym_Kind_constant;
    sym->ir = sem.irid_type;
    hash_map_put(&sem.builtins, sem.str_type, sym);
  }

  {
    sem.irid_float = &new(sem.irs);
    sem.irid_float->kind = Ir_Kind_ieee;
    sem.str_float = str_from_cstr("float");
    Sym* sym = arena_push_zero(sem.perm_arena, sizeof(Sym));
    sym->kind = Sym_Kind_constant;
    sym->ir = sem.irid_float;
    hash_map_put(&sem.builtins, sem.str_float, sym);
  }

  {
    sem.irid_foreign = &new(sem.irs);
    sem.irid_foreign->kind = Ir_Kind_foreign;
    sem.str_foreign = str_from_cstr("foreign");
    Sym* sym = arena_push_zero(sem.perm_arena, sizeof(Sym));
    sym->kind = Sym_Kind_constant;
    sym->ir = sem.irid_foreign;
    hash_map_put(&sem.builtins, sem.str_foreign, sym);
  }

  sem.perm_arena = arena;
  sem.temp_arena = arena_init(arena->capacity);
  sem.current_ir = 0;
  sem.current_block = 0;
  sem.sccid = 0;
  sem.type_of_irs = arena_push_zero_type(arena, Type*, 3 * sources->ast_count);
  sem.types = pool(arena, Type, 3 * sources->ast_count);

  sem.elements = arena_push_type(arena, I32, 3 * sources->ast_count);

  fa_init(sem.perm_arena, sem.foreign_funs, sources->ast_count);
  fa_add(sem.foreign_funs, 0);

  sem.type_set      = hash_set_init(arena, sources->ast_count);
  sem.type_type_set = hash_set_init(arena, sources->ast_count);
  sem.record_set    = hash_set_init(arena, sources->ast_count);
  sem.scalar_set    = hash_set_init(arena, sources->ast_count);
  sem.pointer_set   = hash_set_init(arena, sources->ast_count);
  sem.array_set     = hash_set_init(arena, sources->ast_count);
  sem.span_set      = hash_set_init(arena, sources->ast_count);
  sem.function_set  = hash_set_init(arena, sources->ast_count);
  sem.join_set      = hash_set_init(arena, sources->ast_count);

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
  type_of_ir_put(sem.irid_bits, sem.fun_bits);

  sem.fun_float = &new(sem.types);
  sem.fun_float->kind = Type_Kind_none;
  type_of_ir_put(sem.irid_float, sem.fun_float);

  sem.fun_len = &new(sem.types);
  sem.fun_len->kind = Type_Kind_none;
  type_of_ir_put(sem.irid_len, sem.fun_len);

  sem.fun_type_type = &new(sem.types);
  sem.fun_type_type->kind = Type_Kind_none;
  type_of_ir_put(sem.irid_type, sem.fun_type_type);

  {
    sem.str_c = str_from_cstr("c");

    sem.fun_foreign_c = &new(sem.types);
    sem.fun_foreign_c->kind = Type_Kind_none;
    Record* record_foreign = type_record_init(1);
    record_foreign->types[0] = sem.fun_foreign_c;
    record_foreign->names[0] = sem.str_c;
    hash_map_put_i32(&record_foreign->position_from_name, sem.str_c, 0);
    sem.rec_foreign = type_record(record_foreign);
    type_of_ir_put(sem.irid_foreign, sem.rec_foreign);
  }

  sem.bytes_range = type_range(I8_MIN, I8_MAX);

  sem.type_len      = type_size_defined(64, type_range(0, I64_MAX));
  sem.type_zero     = type_int(0);
  sem.type_one      = type_int(1);
  sem.type_zero_one = type_range(0, 1);

  sem.str_ptr = str_from_cstr("ptr");

  {
    sem.str_main = str_from_cstr("main");
    sem.ast_loc  = ast->loc;
    Fun* fun = sem_fun_enter();
         fun->name = sem.str_main;
         fun->global = true;

    Var* arg_var = sem_var_new();
         arg_var->name = str_from_cstr("__arg");
    fun->arg_var = sem_push_arg(arg_var);

    Ast* node = arena_push(sem.perm_arena, sizeof(Ast));
         node->kind = Ast_Kind_record;
         node->loc  = ast->loc;
         node->list = arena_push_zero(sem.perm_arena, sizeof(Ast_List));
    sem_var_declare(arg_var, node);
  }
  sem.irid_none = sem_push_none();

  if (setjmp(sem.fatal) != 0) {
    sem.fatal_ready = false;
    arena_free(sem.temp_arena);
    arena_free(sem.temp_block_arena);
    arena_free(sem.temp_var_arena);
    arena_free(sem.temp_ir_arena);
    return (Fun_Pool){0};
  }
  sem.fatal_ready = true;
  sem.fatal_ready   = true;

  for (I32 i = 0; i < sources->pool.length; i++) {
    Source* source = &sources->pool.base[i];
    if (source->ast) {
      Var* var = sem_var_new();
      var->state = Var_State_unresolved;
      var->cell->global = true;
      var->name = source->path;
      source->ir_var = sem_push_var(var);
    }
  }

  for (I32 i = 0; i < sources->pool.length; i++) {
    Source* source = &sources->pool.base[i];
    if (source->ast) {
      sem_scope_enter(source->ast->binary.lhs);
      sem_fun_temp();

      Loc saved = sem.ast_loc;
      Hash_Map* scope = sem_scope_leave();
      Rec* rec = sem_record_new(scope->len);
      for (I32 j = 0; j < scope->len; j++) {
        Str* str = scope->list[j];
        Sym* sym = hash_map_get(*scope, str);
        sem.ast_loc = sym->ast->loc;
        rec->names[j] = str;
        rec->irs[j]   = sem_push_unary(Ir_Kind_typeof_load, sym->ir);
        hash_map_put_i32(&rec->position_from_name, str, j);
      }
      sem.ast_loc = saved;

      Ir* ir = sem_push_group(rec);
      Var* var = source->ir_var->var;
           var->blocks = sem_fun_temp_end();
           var->declared_ir = ir;
           var->kind = Var_Kind_declared;
    }
  }

  sem_ast(ast);
  sem_fun_leave();
  // sem_scope_leave();
  // del(sem.scope_stack);

  sem.fatal_ready = false;
  arena_free(sem.temp_block_arena);
  arena_free(sem.temp_var_arena);
  arena_free(sem.temp_ir_arena);
  return sem.funs;
}

void _test_ir(Cstr source_data, Cstr expected, Cstr file_name, I32 line) {
  Sources   sources = sources_init(16, 256);
  Str_View  source_sv = str_view_from_cstr(source_data);
  Source*   source  = sources_add_str_view(&sources, source_sv);
  Tokens    tokens  = lex_source(source, &sources.diags);
  Ast*   ast   = parse_tokens(&sources, tokens);
  Arena* arena = arena_init(KB(1) * sources.ast_count);

  Fun_Pool funs = sem_ast_root(&sources, arena, ast);
  {
    Cstr result = cstr_from_funs(arena, funs);
    test_at_source(result, expected, file_name, line, source_data);
  }
  if (diags_has_errors(&sources.diags)) {
    fputs(diag_render_all(arena, &sources.diags, false), stdout);
    assert(0);
  }
  arena_free(sem.temp_arena);
  arena_free(arena);
  str_free();
  arena_free(source->arena);
  sources_free(&sources);
}

#define test(source, expected) _test_ir(source, expected, __FILE__, __LINE__)

void ir_test(void) {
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

void _test_sem(Cstr source_data, Cstr expected, Cstr file_name, I32 line) {
  Sources   sources   = sources_init(16, 256);
  Str_View  prepend   = str_view_from_cstr("use import \"basic\"\n");
  Str_View  sv_source = str_view_from_cstr(source_data);
  Str_View  combined  = str_view_cat(prepend, sv_source);
  Source*   source    = sources_add_str_view(&sources, combined);
  Tokens    tokens    = lex_source(source, &sources.diags);
  Ast*      ast       = parse_tokens(&sources, tokens);
  Arena*    arena     = arena_init(KB(2) * sources.ast_count);

  Fun_Pool funs = sem_ast_root(&sources, arena, ast);
  {
    Cstr result = cstr_from_funs(arena, funs);
    test_at_source(result, expected, file_name, line, source_data);
  }
  if (diags_has_errors(&sources.diags)) {
    fputs(diag_render_all(arena, &sources.diags, false), stdout);
    assert(0);
  }
  sem_funs(arena, funs, &sources.diags);
  if (diags_has_errors(&sources.diags)) {
    fputs(diag_render_all(arena, &sources.diags, false), stdout);
    assert(0);
  }
  {
    Cstr result = cstr_from_sem(arena, funs);
    test_at_source(result, expected, file_name, line, source_data);
  }
  arena_free(arena);
  str_free();
  arena_free(source->arena);
  str_view_free(combined);
  sources_free(&sources);
}

#define test(source, expected) _test_sem(source, expected, __FILE__, __LINE__)

void sem_test(void) {
  // test("for i : 0..1\n i + 2", "");
  // test("a:I32; for i : 0..a do i + 2", "");
  // test("I32 0; a:(x:I32; y:I32); a.x + a.y","");
  // test("while 0..1 do {a: (x:I32 1; y: I32 0..2) \\ (x:I32 2); if a.x == 1 do if 0..4 && 0..5 do a.y}", "");
  // test("a: (x:I32 1; y: I32 2) \\ (x:I32 2; z: I32 3); if a.x == 1 do a.x + a.y else a.x + a.z", "");
  // test("A:(a:I32 0; b:I32 5); B:(a:I32 1; c:I32 4); ab: A\\B; if ab.a == 1 do ab.c else ab.b", "");
  // test("A:(a:I32 0; b:I32 5); B:(a:I32 1; c:I32 4); ab: A\\B; if ab.a == 1 do ab.c", "");
  // test("a:(x:I32; y:I32); use a; x = 1; y = 2; x+y", "");
  // test("foo:(a:0..1) -> I32\n return a+2;\nfoo(1)", "");
  // test("a:(0..2); if a && 1 do a else a", "");
  // test("a:(0..2); b:(0..2); c:(0..2); if (a && b) && c do a+b else a+b", "");
  // test("a:(0..2); b:(0..2); c:(0..2); if (a && b) && c do a+b+c else a+b+c", "");
  // test("c:0..1 = 0; a:2..5; if (0..1) do { c = 1; a = 3 } else { c = 0; a = 4 }; c = 0..1; if c do a else a", "");
  // test("v:(0..2); c:(0..2); if (0..1) do { c = 0; v = 1 } else { c = 1; v = 2 }; if 3 do 4 else 5; if c do 6 else 7; v", "");
  // test("v:(2..4); c:(0..1); if 0..1 do { c = 0; v = 2 } else { c = 1; v = 3 }; v; if c do v else v", "");
  //
  // test("a:(0..2) = 0; b:(0..2); if (0..1) do a = 1; c:B8 = a && b; c = 0..1; if c do a+b else a+b", "");
  // test("a:(0..2) = 0; b:(0..2); if (0..1) do a = 1; c:B8 = a && b; c = 1; if c do a+b else a+b", "");
  // test("c:0..1 = 0; x:0..2; while 1 do { if c do x; c = 0..1 }", "");
  // test_diag("a", Diag_Code_undefined_name);
  // test_diag("a : 1\n{ a : 2 }", Diag_Code_shadowed_declaration);
  // test_diag("a : 1\na = 2", Diag_Code_assign_to_constant);
  // test_diag("a : (x:I32)\na.y", Diag_Code_unknown_field);
  // test_diag("a : (x:I32)\na = (y:I32)", Diag_Code_type_mismatch);
  // test_diag("a : \"\\q\"", Diag_Code_invalid_escape);
  // test_diag("f : (x:I32) -> x\nf(\"s\")", Diag_Code_call_argument_mismatch);
  // test_diag("a : 1 + \"s\"", Diag_Code_invalid_operand);
  // test_diag("if (x:1) do 1", Diag_Code_invalid_condition);
  // test_diag("a : b\nb : a", Diag_Code_cyclic_declaration);
  // test_diag("1 = 2", Diag_Code_invalid_assignment_target);
  // test_diag("a : (if 1 do 2)", Diag_Code_unsupported_construct);
  // test_diag("break", Diag_Code_unsupported_construct);
  // test("A:(a:(x:I32 1); b:I32 5); B:(a:(x:I32 2); c:I32 4); ab: A\\B; if ab.a.x == 1 do ab.b else ab.c", "");
  // test("A:(a:(b:(x:I32 1); p:I32 5); q:I32 7); B:(a:(b:(x:I32 2); r:I32 4); s:I32 6); ab: A\\B; if ab.a.b.x == 1 do ab.q else ab.s", "");
  // test("A:(a:(x:I32 1); r:(y:I32 5)); B:(a:(x:I32 2); r:(y:I32 6)); ab: A\\B; ab.r; if ab.a.x == 1 do ab.r.y else ab.r.y", "");
  // test("a:(x:F32); a = (10;); a.x", "");
  // test("A:(a:I32; b:I32); ab: A; ab.a ", "");
  // test("putchar: #foreign.c \"putchar\" type (char:I32) -> I32", "");
  // test("a: Str = \"Hi\"; a.len; a[0]", "");
  // test("a: I32, (x:I32); a = 1; a", "");
  // test("a: @I32, (x:I32); b: I32; a = @b; a@ = 7; a@; a.x = 4; a.x + b + a@; a", "");
  // test("a: Str; a.len = 10; a.len;", "");
  // test("a: @I32, (x:I32); a = @b; a.x = 4; a", "");
  // test("a: Str; a.len = 1", "");
  // test("a:(x:I32; y:I16); a = (1; 2); a.x + a.x; a.y+a.y; a", "");
  // test("a:(x:I32; y:I32); a = (y:1; x:2); a.x", "");
  // test("a: 8'bits 0..100 = 30; a+10", "");
  // test("a: I32 = 3; a+a", "");
  // test("B8: type 8'bits (0\\1); a: B8 = 0; a = 1; if a do {c: B8 = 0; a+c}; a+a", "");
  // test("foo:#c foo () -> 1", "");
  // test("a:I32 = 0; while 0\\1 do {a = a+1; a}; a", "");
  // test("n:I32; i:I32 = 0; while n > 0 do { n = n / 10; i = i + 1 }; i+n", "");
  // test("a:[2]I32; a[0] = 1; a[0] + a[1]", "");
  // test("a:12\\13 = 12; b:I32; b = a", "");
  // test("a:I32 = 70; c:@a\\@a; a + c@", "");
  // test("a:I32 = 70; b:I32 = 50; a+b; c:@a\\@b; c@ = 30; a+b", "");
  // test("a:I32 = 70; b:@I32 = @a;", "");
  // test("putchar: #c putchar (char:I32) -> I32; a:(x:66; y:I32); putchar(a.x)", "");
  // test("a:(x:I32; y:I32); a.x = 1; a.x + a.x", "");
  // test("a: (x:I32; y:I32); b:(x:I32; y:I32); c:@a\\@b; a = (x:1; y:2); b = (x:3; y:4); c@.x", "");
  // test("a: (x:1\\2; y:I32); b:(x:2\\3; y:I32); c:@a\\@b; a = (x:1; y:2); b = (x:3; y:4); c@.x = 2", "");
  // test("a: (x:I32; y:I32); b:(y:I32; x:I32); c:@a\\@b; a = (x:1; y:2); b = (x:3; y:4); c@.x", "");
  // test("a: (x:0\\1\\3; y:2\\4\\5); b: @(0\\1\\3); a=(x:1; y:2); b=@a.x; if b@ do { a = (x:0; y:5); b@=3; a.y = 4; }", "");
  // test("a: (x:0\\1); a.x=1; if 2 do { a.x = 0 }; if a.x == 0 do a.x", "");
  // test("a: 0\\1; a=1; if 2 do { a = 0 }; a", "");
  // test("a: 0\\1; a=1; if 2 do { a = 0 }; if a do {a+a}; a+a", "");
  // test("a: (x:0\\1; y:2\\3); a = (x:0; y:2); if 5 do { a = (x:1; y:3) }; if a.x == 1 do {a.x}", "");
  // test("a: 0\\1; b: 1\\2; c: @(0\\1\\2); a = 0; b = 2; c = @a; if 3 do { c = @b }; c @= 1; a+b", "");
  // test("a: 0\\1; b: 1\\2; c: @(0\\1\\2); a = 0; b = 2; c = @a; if 3 do { c = @b }; if c == @a do {c @= 1}; a+b", "");
  // test("a: 1\\2; while 2 do { a = 1 }; a+a", "");
  // test("a: 1\\2\\3; a = 2; while 2 do { if 3 do { a = 1 } }; a+a", "");
  // test("a: 1\\2; b:@a; b@", "");
  // test("a: 1", "");
  // test("b: a; a: 1", "");
  // test("a: b; b: a", ""); // cyclic dependancy
  // test("b+b; b: a; a: 1", "");
  // test("a: @b; b: @a; b@", ""); // cycle during string builder
  // test("a : 1; b : a; c : b+a; c; c", "");
  // test("A: (val:1; next:@B); B: (val:2; next:@A); a: A; b: B; a.next = @b; a.next@.val", "");
  // test("A: (val:1; next:@A); a: A; a.next = @a; a.next@.val", "");
  // test("a: 1\\2\\3; a = 1; if 0 do { a=2; if 1 do { a+a } }; a+a", "");
  // test("a:I32; b: B8; a = b; a", "");
  // test("str: Str; str[0]", "");
  // test("a:I32; a=0; while a < 8 do {a = a + 1}; a", "");
  // test("a:I32; a=0; while a != 8 do {a = a + 2}; a", "");
  // test("a:I32; a=0; while a != 8 do {a = a + 3}; a", "");
  // test("a:I32; a=5; while a > 0 do {a = a - 1}; a", "");
  // test("a:I32; b:I32; a=0; while a < 8 do {b=0; while b != 3 do { b = b + 1 }; a = a + 1}; a", "");
  // test("a:I32; b:I32; a=0; b=0; while a < 8 do {while b != 3 do { b = b + 1 }; a = a + 3}; a+b", "");
  // test("a:I32; if a != 10 do {a = 1}; a", "");
  // test("I32 = 0; I32", "");
  // test("Vec2 : (x:I32; y:I32); Vec2 = (x:1+2; y:2+3); Vec2.x + Vec2.y", "");
  // test("a:I32 = 2; a=3; a+a", "");
  // test("foo:(a:I32; b:I32) -> a+b; foo(b:1; a:2)", "");
  // test("foo:(a:I32) -> { if 1\\2 return 2 else return 3 }; foo(2)", "");
  // test("foo:() I32 -> I32 bar(); bar:()->foo()", "");
  // test("if 1\\2 do 3 else 4;", "");
  // test("a:I32; b:@I32; b = @a; b@ = 1", "");
  // test("a:I32; foo:() -> a;", "");
  // test("putchar: #c putchar (char:I32) -> I32", "");
  // test("a : 1; a = 1", "");
  // test("a:I32; b:I32; p:@I32; p = @a; p = @b", "");
  // test("putchar: #c putchar (char:I32) -> I32; putchar(60)", "");
  // test("f:#c foo ()->1", "");
  // test("foo : (a:I32; b:I32) -> a+b", "");
  // test("foo : (a:I32) -> a+2; foo(1)", "");
}

#undef test
