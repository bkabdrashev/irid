typedef enum Diag_Severity {
  Diag_Note    = 0,
  Diag_Warning = 1,
  Diag_Error   = 2,
} Diag_Severity;

typedef enum  Diag_Code {
  Diag_Code_none = 0,

  Diag_Code_unknown_character,
  Diag_Code_invalid_digit,
  Diag_Code_unterminated_string,
  Diag_Code_unterminated_comment,
  Diag_Code_missing_digits,
  Diag_Code_number_overflow,

  Diag_Code_expected_token,
  Diag_Code_expected_expression,
  Diag_Code_unexpected_token,
  Diag_Code_unclosed_delimiter,
  Diag_Code_unmatched_delimiter,
  Diag_Code_duplicate_declaration,
  Diag_Code_bad_declaration_target,
  Diag_Code_expected_block,
  Diag_Code_too_many_errors,

  Diag_Code_undefined_name,
  Diag_Code_not_assignable,
  Diag_Code_shadowed_declaration,
  Diag_Code_invalid_function_parameter,
  Diag_Code_unsupported_construct,
  Diag_Code_invalid_assignment_target,
  Diag_Code_invalid_field_access,

  Diag_Code_type_mismatch,
  Diag_Code_unknown_field,
  Diag_Code_not_assigned,
  Diag_Code_join_field_missing,
  Diag_Code_join_field_mismatch,
  Diag_Code_empty_narrowed_record,
  Diag_Code_invalid_escape,
  Diag_Code_call_argument_mismatch,
  Diag_Code_invalid_operand,
  Diag_Code_assign_to_constant,
  Diag_Code_invalid_store,
  Diag_Code_invalid_dereference,
  Diag_Code_unsupported_semantics,
  Diag_Code_cyclic_declaration,
  Diag_Code_invalid_condition,
  Diag_Code_invalid_array_length,
  Diag_Code_invalid_field_base,
  Diag_Code_join_layout_mismatch,

  Diag_Code_opened_here,
  Diag_Code_previous_declaration,
} Diag_Code;

typedef struct Var Var;
typedef struct Type Type;
typedef union Diag_Data Diag_Data;
union Diag_Data {
  Str* name;
  Cstr text;
  Type* type;
  U32  unknown_char;
  struct Diag_Expected { Token_Kind expected; Token_Kind found; B8 end_of_line; } expected;
  struct Diag_Delimiter { Token_Kind open; Token_Kind close; }                   delimiter;
  struct Diag_Invalid_Digit { I32 digit; I32 base; }                            invalid_digit;
  struct Diag_Types { Type* expected; Type* found; }                             types;
  struct Diag_Operand { Cstr op; Type* type; }                                   operand;
  struct Diag_Missing { Str* name; Type* type; }                                 missing;
};

typedef struct Diag Diag;
struct Diag {
  Diag_Severity severity;
  Diag_Code     code;
  Loc           loc;
  Diag_Data     data;
  I32           note_of;
  Cstr          compiler_file;
  I32           compiler_line;
};

// Toggle this to include the compiler source location that emitted each
// diagnostic. Useful when a diagnostic points at compiler code rather than
// user source, or when tracking down an unexpected error.
#ifndef DIAG_SHOW_COMPILER_LOCATION
#define DIAG_SHOW_COMPILER_LOCATION 1
#endif

#define DIAG_ERROR_LIMIT 50

typedef struct Diags Diags;
struct Diags {
  Diag* base;
  I32   length;
  I32   cap;
  I32   error_count;
  I32   warning_count;
  B8    limit_hit;
};

typedef struct Sources Sources;
struct Sources {
  Arena*      temp_arena;
  I32         max_length;
  I32         ast_count;
  I32         str_count;
  I32         char_count;
  Source_Pool pool;
  Internal    paths;
  Diags       diags;
  Hash_Map    map;   // path -> source
};

Sources sources_init(I32 max_sources_count, I32 max_diags) {
  Umi total_max_alloc = 0;
  total_max_alloc += hash_map_alloc_size(max_sources_count);
  total_max_alloc += sizeof(Source) * max_sources_count;
  total_max_alloc += hash_set_alloc_size(max_sources_count);
  total_max_alloc += max_sources_count * 256;
  total_max_alloc += sizeof(Diag) * 256;
  total_max_alloc += arena_alloc_size(KB(4)); // for temp stuff
  Arena* arena = arena_init(total_max_alloc);
  Arena* temp  = arena_part(arena, KB(4));

  Sources sources = {};
          sources.temp_arena = temp;
          sources.max_length = max_sources_count;
          sources.pool       = pool(arena, Source, max_sources_count);
          sources.paths      = internal_init(arena, max_sources_count);
          sources.map        = hash_map_init(arena, max_sources_count);
          sources.diags.base = arena_push_zero_type(arena, Diag, 256);
          sources.diags.limit_hit = false;
          sources.diags.cap  = max_diags;
  return sources;
}

void sources_free(Sources* sources) {
  for (I32 i = 0; i < sources->map.len; i++) {
    Str* path = sources->map.list[i];
    Source* source = hash_map_get(sources->map, path);
    arena_free(source->arena);
  }
  arena_free(sources->paths.arena);
}

Source* sources_add_str_view(Sources* sources, Str_View str_view) {
  Umi length = str_view.length;
  Cstr data  = str_view.base;
  Arena* arena = arena_init(KB(1) * length);
  I32 line_count = 1;
  for (Umi i = 0; i < length; i++) {
    if (data[i] == '\n') {
      line_count += 1;
    }
    else if (data[i] == '\r') {
      line_count += 1;
      if (i + 1 < length && data[i+1] == '\n') i += 1;
    }
  }

  U32* line_starts = arena_push_type(arena, U32, line_count + 1);
  line_starts[0] = 0;
  I32 line = 1;
  for (Umi i = 0; i < length; i++) {
    if (data[i] == '\n') {
      line_starts[line++] = (U32)(i + 1);
    }
    else if (data[i] == '\r') {
      if (i + 1 < length && data[i+1] == '\n') i += 1;
      line_starts[line++] = (U32)(i + 1);
    }
  }
  line_starts[line] = length; // NOTE: line_end[i] == line_start[i+1]
  assert(line == line_count);

  Source* source = &new(sources->pool);
          source->arena       = arena;
          source->data        = data;
          source->length      = length;
          source->line_starts = line_starts;
          source->line_count  = line_count;
  return source;
}

Source* sources_add(Sources* sources, Str_View path) {
  if (sources->map.len >= sources->max_length) assert(0);

  B8 is_extension_present = false;
  for (I32 i = (I32)path.length - 1; i >= 0; i--) {
    if (path.base[i] == '.') {
      is_extension_present = true;
      break;
    }
  }

  Str_View extension = str_view_from_cstr("irid");
  if (!is_extension_present) {
    C8* new_base = arena_push(sources->temp_arena, path.length + 5);
    for (Umi i = 0; i < path.length; i++) {
      new_base[i] = path.base[i];
    }
    new_base[path.length] = '.';
    for (Umi i = 0; i < extension.length; i++) {
      new_base[i + path.length + 1] = extension.base[i];
    }
    path.base = new_base;
    path.length += extension.length+1;
  }

  Str* internal_path = internal_from_str_view(&sources->paths, path);
  Str_View file_view = file_read(internal_path->base);
  if (file_view.length >= INT32_MAX) assert(0);


  Source* source = hash_map_get(sources->map, internal_path);
  if (!source) {
    source = sources_add_str_view(sources, file_view);
    source->path = internal_path;
    hash_map_put(&sources->map, internal_path, source);
  }
  return source;
}

Diag* diag_push_impl(Diags* diags, Diag_Severity severity, Diag_Code code, Loc loc, I32 note_of, Cstr compiler_file, I32 compiler_line) {
  if (!diags || diags->limit_hit) return NULL;
  if (severity == Diag_Error && diags->error_count >= DIAG_ERROR_LIMIT) {
    diags->limit_hit = true;
    return NULL;
  }
  if (diags->length >= diags->cap) {
    if (severity == Diag_Error) {
      diags->limit_hit = true;
    }
    return NULL;
  }
  Diag* diag = &diags->base[diags->length++];
  *diag = (Diag){
    .severity      = severity,
    .code          = code,
    .loc           = loc,
    .note_of       = note_of,
    .compiler_file = compiler_file,
    .compiler_line = compiler_line,
  };
  if (severity == Diag_Error) {
    diags->error_count += 1;
  }
  else if (severity == Diag_Warning) {
    diags->warning_count += 1;
  }
  return diag;
}

B8 diags_has_errors(Diags* diags) {
  return diags->error_count > 0 || diags->limit_hit;
}

Diag* diag_error_impl(Diags* diags, Diag_Code code, Loc loc, Cstr compiler_file, I32 compiler_line) {
  return diag_push_impl(diags, Diag_Error, code, loc, -1, compiler_file, compiler_line);
}

Diag* diag_warning_impl(Diags* diags, Diag_Code code, Loc loc, Cstr compiler_file, I32 compiler_line) {
  return diag_push_impl(diags, Diag_Warning, code, loc, -1, compiler_file, compiler_line);
}

Diag* diag_note_impl(Diags* diags, I32 parent, Diag_Code code, Loc loc, Cstr compiler_file, I32 compiler_line) {
  return diag_push_impl(diags, Diag_Note, code, loc, parent, compiler_file, compiler_line);
}

#define diag_error(diags, code, loc) \
  diag_error_impl((diags), (code), (loc), __FILE__, __LINE__)
#define diag_warning(diags, code, loc) \
  diag_warning_impl((diags), (code), (loc), __FILE__, __LINE__)
#define diag_note(diags, parent, code, loc) \
  diag_note_impl((diags), (parent), (code), (loc), __FILE__, __LINE__)

Cstr cstr_from_diag_code(Diag_Code code) {
  switch (code) {
  case Diag_Code_unknown_character:      return "L001";
  case Diag_Code_invalid_digit:          return "L002";
  case Diag_Code_unterminated_string:    return "L003";
  case Diag_Code_unterminated_comment:   return "L004";
  case Diag_Code_missing_digits:         return "L005";
  case Diag_Code_number_overflow:        return "L006";
  case Diag_Code_expected_token:         return "P001";
  case Diag_Code_expected_expression:    return "P002";
  case Diag_Code_unexpected_token:       return "P003";
  case Diag_Code_unclosed_delimiter:     return "P004";
  case Diag_Code_unmatched_delimiter:    return "P005";
  case Diag_Code_duplicate_declaration:  return "P006";
  case Diag_Code_bad_declaration_target: return "P007";
  case Diag_Code_expected_block:         return "P008";
  case Diag_Code_too_many_errors:        return "P009";
  case Diag_Code_undefined_name:         return "G001";
  case Diag_Code_not_assignable:         return "G002";
  case Diag_Code_shadowed_declaration:   return "G003";
  case Diag_Code_invalid_function_parameter: return "G004";
  case Diag_Code_unsupported_construct:  return "G005";
  case Diag_Code_invalid_assignment_target: return "G006";
  case Diag_Code_invalid_field_access:   return "G007";
  case Diag_Code_type_mismatch:          return "S001";
  case Diag_Code_unknown_field:          return "S002";
  case Diag_Code_join_field_missing:     return "S003";
  case Diag_Code_join_field_mismatch:    return "S004";
  case Diag_Code_empty_narrowed_record:  return "S005";
  case Diag_Code_invalid_escape:         return "S006";
  case Diag_Code_call_argument_mismatch: return "S007";
  case Diag_Code_invalid_operand:        return "S008";
  case Diag_Code_assign_to_constant:     return "S009";
  case Diag_Code_invalid_store:          return "S010";
  case Diag_Code_invalid_dereference:    return "S011";
  case Diag_Code_unsupported_semantics:  return "S012";
  case Diag_Code_cyclic_declaration:     return "S013";
  case Diag_Code_invalid_condition:      return "S014";
  case Diag_Code_invalid_array_length:   return "S015";
  case Diag_Code_invalid_field_base:     return "S016";
  case Diag_Code_join_layout_mismatch:   return "S017";
  case Diag_Code_not_assigned:           return "S018";
  case Diag_Code_opened_here:            return "N001";
  case Diag_Code_previous_declaration:   return "N002";
  default:                               return "????";
  }
}

static Cstr diag_color_error(void) { return "\033[1;31m"; }
static Cstr diag_color_warn(void)  { return "\033[1;33m"; }
static Cstr diag_color_note(void)  { return "\033[1;36m"; }
static Cstr diag_color_dim(void)   { return "\033[2m"; }
static Cstr diag_color_reset(void) { return "\033[0m"; }

void string_builder_push_type(String_Builder* sb, Type* type);
void string_builder_push_var (String_Builder* sb, Var* var);
void diag_render_found(String_Builder* sb, Token_Kind kind, Loc loc) {
  if (kind == Token_Kind_source_leave) {
    string_builder_push_cstr(sb, "end of file");
  }
  else if (kind == Token_Kind_source_enter) {
    string_builder_push_cstr(sb, "start of file");
  }
  else if (kind == Token_Kind_error) {
    string_builder_push_cstr(sb, "invalid token");
  }
  else if (kind == Token_Kind_name  || kind == Token_Kind_int
  ||  kind == Token_Kind_float || kind == Token_Kind_str) {
    string_builder_push_cstr(sb, "'");
    string_builder_push_loc_str(sb, loc);
    string_builder_push_cstr(sb, "'");
  }
  else {
    string_builder_push_cstr(sb, "'");
    string_builder_push_cstr(sb, cstr_from_token_kind(kind));
    string_builder_push_cstr(sb, "'");
  }
}

void diag_render_message(String_Builder* sb, Diag* diag) {
  switch (diag->code) {
  case Diag_Code_unknown_character: {
    U8 byte = (U8)diag->data.unknown_char;
    if (isprint(byte)) {
      string_builder_push_cstr(sb, "unknown character '");
      string_builder_push_c8(sb, byte);
      string_builder_push_cstr(sb, "'");
    }
    else {
      string_builder_push_cstr(sb, "unknown character ");
      string_builder_push_hex8(sb, byte);
    }
  } break;
  case Diag_Code_invalid_digit:
    string_builder_push_cstr(sb, "digit '");
    string_builder_push_c8(sb, diag->data.invalid_digit.digit);
    string_builder_push_cstr(sb, "' is not valid in a base-");
    string_builder_push_i64(sb, diag->data.invalid_digit.base);
    string_builder_push_cstr(sb, " literal");
  break;
  case Diag_Code_unterminated_string:
    string_builder_push_cstr(sb, "unterminated string literal");
  break;
  case Diag_Code_unterminated_comment:
    string_builder_push_cstr(sb, "unterminated block comment");
  break;
  case Diag_Code_missing_digits:
    string_builder_push_cstr(sb, "expected at least one digit after '");
    string_builder_push_cstr(sb, diag->data.text);
    string_builder_push_cstr(sb, "'");
  break;
  case Diag_Code_number_overflow:
    string_builder_push_cstr(sb, "numeric literal is too large");
  break;
  case Diag_Code_expected_token:
    string_builder_push_cstr(sb, "expected '");
    string_builder_push_cstr(sb, cstr_from_token_kind(diag->data.expected.expected));
    string_builder_push_cstr(sb, "' but found ");
    diag_render_found(sb, diag->data.expected.found, diag->loc);
  break;
  case Diag_Code_expected_expression:
    if (diag->data.expected.end_of_line) {
      string_builder_push_cstr(sb, "expected an expression, found end of line");
    }
    else {
      string_builder_push_cstr(sb, "expected an expression, found ");
      diag_render_found(sb, diag->data.expected.found, diag->loc);
    }
  break;
  case Diag_Code_unexpected_token:
    string_builder_push_cstr(sb, "unexpected ");
    diag_render_found(sb, diag->data.expected.found, diag->loc);
  break;
  case Diag_Code_unclosed_delimiter:
    string_builder_push_cstr(sb, "expected '");
    string_builder_push_cstr(sb, cstr_from_token_kind(diag->data.delimiter.close));
    string_builder_push_cstr(sb, "' to close this '");
    string_builder_push_cstr(sb, cstr_from_token_kind(diag->data.delimiter.open));
    string_builder_push_cstr(sb, "'");
  break;
  case Diag_Code_unmatched_delimiter:
    string_builder_push_cstr(sb, "unmatched '");
    string_builder_push_cstr(sb, cstr_from_token_kind(diag->data.delimiter.open));
    string_builder_push_cstr(sb, "'");
  break;
  case Diag_Code_duplicate_declaration:
    string_builder_push_cstr(sb, "duplicate declaration of '");
    string_builder_push_str(sb, diag->data.name);
    string_builder_push_cstr(sb, "'");
  break;
  case Diag_Code_bad_declaration_target:
    string_builder_push_cstr(sb, "expected a name before ':'");
  break;
  case Diag_Code_expected_block:
    string_builder_push_cstr(sb, "expected an indented block");
  break;
  case Diag_Code_too_many_errors:
    string_builder_push_cstr(sb, "too many errors emitted; stopping now");
  break;
  case Diag_Code_undefined_name:
    string_builder_push_cstr(sb, "use of undeclared name '");
    string_builder_push_str(sb, diag->data.name);
    string_builder_push_cstr(sb, "'");
  break;
  case Diag_Code_not_assignable:
    string_builder_push_cstr(sb, "cannot assign to '");
    string_builder_push_str(sb, diag->data.name);
    string_builder_push_cstr(sb, "'");
  break;
  case Diag_Code_shadowed_declaration:
    string_builder_push_cstr(sb, "declaration of '");
    string_builder_push_str(sb, diag->data.name);
    string_builder_push_cstr(sb, "' shadows a previous declaration");
  break;
  case Diag_Code_invalid_function_parameter:
    string_builder_push_cstr(sb, "invalid function parameter: ");
    string_builder_push_cstr(sb, diag->data.text);
  break;
  case Diag_Code_unsupported_construct:
    string_builder_push_cstr(sb, diag->data.text);
    string_builder_push_cstr(sb, " is not supported yet");
  break;
  case Diag_Code_invalid_assignment_target:
    string_builder_push_cstr(sb, "cannot assign to this expression");
  break;
  case Diag_Code_invalid_field_access:
    string_builder_push_cstr(sb, "field access requires a name or an integer index");
  break;
  case Diag_Code_type_mismatch:
    string_builder_push_cstr(sb, "type mismatch: expected ");
    string_builder_push_type(sb, diag->data.types.expected);
    string_builder_push_cstr(sb, ", found ");
    string_builder_push_type(sb, diag->data.types.found);
  break;
  case Diag_Code_unknown_field:
    string_builder_push_cstr(sb, "record has no field named '");
    string_builder_push_str(sb, diag->data.name);
    string_builder_push_cstr(sb, "'");
  break;
  case Diag_Code_not_assigned:
    string_builder_push_cstr(sb, "'");
    string_builder_push_str(sb, diag->data.name);
    string_builder_push_cstr(sb, "' is not assigned on all paths");
  break;
  case Diag_Code_join_field_missing:
    string_builder_push_cstr(sb, "field '");
    string_builder_push_str(sb, diag->data.missing.name);
    string_builder_push_cstr(sb, "' is not present in every possible record: ");
    string_builder_push_type(sb, diag->data.missing.type);
  break;
  case Diag_Code_join_field_mismatch:
    string_builder_push_cstr(sb, "field '");
    string_builder_push_str(sb, diag->data.name);
    string_builder_push_cstr(sb, "' has an inconsistent layout across joined records");
  break;
  case Diag_Code_empty_narrowed_record:
    string_builder_push_cstr(sb, "cannot access field '");
    string_builder_push_str(sb, diag->data.name);
    string_builder_push_cstr(sb, "' of an empty narrowed record");
  break;
  case Diag_Code_invalid_escape:
    string_builder_push_cstr(sb, "invalid escape sequence '");
    string_builder_push_cstr(sb, diag->data.text);
    string_builder_push_cstr(sb, "' in string literal");
  break;
  case Diag_Code_call_argument_mismatch:
    string_builder_push_cstr(sb, "invalid argument: ");
    string_builder_push_type(sb, diag->data.types.found);
    string_builder_push_cstr(sb, "\nexpected: ");
    string_builder_push_type(sb, diag->data.types.expected);
  break;
  case Diag_Code_invalid_operand:
    string_builder_push_cstr(sb, "invalid operand of type ");
    string_builder_push_type(sb, diag->data.operand.type);
    string_builder_push_cstr(sb, " for '");
    string_builder_push_cstr(sb, diag->data.operand.op);
    string_builder_push_cstr(sb, "'");
  break;
  case Diag_Code_assign_to_constant:
    string_builder_push_cstr(sb, "cannot assign to constant '");
    string_builder_push_type(sb, diag->data.type);
    string_builder_push_cstr(sb, "'");
  break;
  case Diag_Code_invalid_store:
    string_builder_push_cstr(sb, "cannot assign to this expression");
  break;
  case Diag_Code_invalid_dereference:
    string_builder_push_cstr(sb, "cannot dereference a value of type ");
    string_builder_push_type(sb, diag->data.types.found);
  break;
  case Diag_Code_unsupported_semantics:
    string_builder_push_cstr(sb, diag->data.text);
    string_builder_push_cstr(sb, " is not supported yet");
  break;
  case Diag_Code_cyclic_declaration:
    string_builder_push_cstr(sb, "cyclic declaration of '");
    string_builder_push_str(sb, diag->data.name);
    string_builder_push_cstr(sb, "'");
  break;
  case Diag_Code_invalid_condition:
    string_builder_push_cstr(sb, "condition must have a scalar type, found ");
    string_builder_push_type(sb, diag->data.types.found);
  break;
  case Diag_Code_invalid_array_length:
    string_builder_push_cstr(sb, "array length must be a single constant, found ");
    string_builder_push_type(sb, diag->data.types.found);
  break;
  case Diag_Code_invalid_field_base:
    string_builder_push_cstr(sb, "cannot access a field of type ");
    string_builder_push_type(sb, diag->data.types.found);
  break;
  case Diag_Code_join_layout_mismatch:
    string_builder_push_cstr(sb, "field has an inconsistent layout across joined records");
  break;
  case Diag_Code_opened_here:
    string_builder_push_cstr(sb, "'");
    string_builder_push_cstr(sb, cstr_from_token_kind(diag->data.delimiter.open));
    string_builder_push_cstr(sb, "' opened here");
  break;
  case Diag_Code_previous_declaration:
    string_builder_push_cstr(sb, "'");
    string_builder_push_str(sb, diag->data.name);
    string_builder_push_cstr(sb, "' was first declared here");
  break;
  default:
    string_builder_push_cstr(sb, "unknown diagnostic");
  break;
  }
}

static I32 diag_display_column(Source* source, U32 line_start, U32 offset) {
  I32 column = 0;
  if (offset > source->length) offset = (U32)source->length;
  for (U32 at = line_start; at < offset; at++) {
    if (source->data[at] == '\t') {
      column = (column / 4 + 1) * 4;
    }
    else {
      column += 1;
    }
  }
  return column;
}

static void diag_render_window(String_Builder* sb, Source* source, U32 start, U32 end, I32 window_start, I32 window_end, I32 line_width) {
  I32 column = 0;
  if (window_start > 0) string_builder_push_cstr(sb, "...");
  for (U32 at = start; at < end; at++) {
    if (column >= window_end) break;
    C8 c = source->data[at];
    if (c == '\t') {
      I32 next = (column / 4 + 1) * 4;
      for (I32 at_column = column; at_column < next; at_column++) {
        if (at_column >= window_start && at_column < window_end) {
          string_builder_push_c8(sb, ' ');
        }
      }
      column = next;
    }
    else {
      if (column >= window_start) string_builder_push_c8(sb, c);
      column += 1;
    }
  }
  if (window_end < line_width) string_builder_push_cstr(sb, "...");
}

static I32 diag_digits(I32 value) {
  I32 result = 1;
  while (value >= 10) {
    value /= 10;
    result += 1;
  }
  return result;
}

static void diag_push_spaces(String_Builder* sb, I32 count) {
  for (I32 i = 0; i < count; i++) {
    string_builder_push_c8(sb, ' ');
  }
}

void diag_render_snippet(String_Builder* sb, Loc loc, Cstr label, Cstr caret_color, B8 color) {
  Source* source = loc.source;

  I32 line        = source_line_index(source, loc.start);
  U32 line_start  = source_line_start(source, line);
  U32 line_end    = source_line_end(source, line);
  I32 caret_start = diag_display_column(source, line_start, loc.start);

  U32 caret_end_offset = loc.end;
  if (caret_end_offset <= loc.start) caret_end_offset = loc.start + 1;
  if (caret_end_offset > line_end) caret_end_offset = line_end;
  I32 caret_end = diag_display_column(source, line_start, caret_end_offset);
  if (caret_end <= caret_start) caret_end = caret_start + 1;

  I32 line_width = diag_display_column(source, line_start, line_end);
  I32 max_width  = 120;
  I32 window_start = 0;
  if (line_width > max_width && caret_start > max_width - 20) {
    window_start = caret_start - 40;
    if (window_start < 0) window_start = 0;
  }
  I32 window_end = window_start + max_width;
  if (window_end > line_width) window_end = line_width;
  I32 prefix_width = window_start > 0 ? 3 : 0;

  I32 shown_caret_start = caret_start;
  if (shown_caret_start < window_start) shown_caret_start = window_start;
  if (shown_caret_start >= window_end && window_end < line_width && window_end > window_start) {
    shown_caret_start = window_end - 1;
  }
  I32 shown_caret_end = caret_end;
  if (shown_caret_end > window_end) shown_caret_end = window_end;
  if (shown_caret_end <= shown_caret_start) {
    shown_caret_end = shown_caret_start + 1;
  }
  I32 caret_column = prefix_width + (shown_caret_start - window_start);
  I32 caret_width  = shown_caret_end - shown_caret_start;
  if (caret_width < 1) caret_width = 1;

  I32 width = diag_digits(line + 1);
  Cstr dim = color ? diag_color_dim() : "";
  Cstr reset = color ? diag_color_reset() : "";
  Cstr caret = color ? caret_color : "";

  diag_push_spaces(sb, width);
  string_builder_push_cstr(sb, dim);
  string_builder_push_cstr(sb, "-->");
  string_builder_push_cstr(sb, reset);
  string_builder_push_cstr(sb, " ");
  if (source->path) {
    string_builder_push_str(sb, source->path);
  }
  else {
    string_builder_push_cstr(sb, "<anonymous>");
  }
  string_builder_push_cstr(sb, ":");
  string_builder_push_i64(sb, line + 1);
  string_builder_push_cstr(sb, ":");
  string_builder_push_i64(sb, caret_start + 1);
  string_builder_push_cstr(sb, "\n");

  diag_push_spaces(sb, width + 1);
  string_builder_push_cstr(sb, dim);
  string_builder_push_cstr(sb, "|");
  string_builder_push_cstr(sb, reset);
  string_builder_push_cstr(sb, "\n");

  diag_push_spaces(sb, width - diag_digits(line + 1));
  string_builder_push_i64(sb, line + 1);
  string_builder_push_cstr(sb, " ");
  string_builder_push_cstr(sb, dim);
  string_builder_push_cstr(sb, "|");
  string_builder_push_cstr(sb, reset);
  string_builder_push_cstr(sb, " ");
  diag_render_window(sb, source, line_start, line_end, window_start, window_end, line_width);
  string_builder_push_cstr(sb, "\n");

  diag_push_spaces(sb, width + 1);
  string_builder_push_cstr(sb, dim);
  string_builder_push_cstr(sb, "|");
  string_builder_push_cstr(sb, reset);
  string_builder_push_cstr(sb, " ");
  diag_push_spaces(sb, caret_column);
  string_builder_push_cstr(sb, caret);
  for (I32 i = 0; i < caret_width; i++) string_builder_push_c8(sb, '^');
  string_builder_push_cstr(sb, reset);
  if (label) {
    string_builder_push_cstr(sb, " ");
    string_builder_push_cstr(sb, label);
  }
  string_builder_push_cstr(sb, "\n");
}

void diag_render_one(String_Builder* sb, Diags* diags, I32 index, B8 color) {
  Diag* diag = &diags->base[index];
  Cstr sev;
  Cstr sev_color;
  switch (diag->severity) {
  case Diag_Error:
    sev = "error";
    sev_color = color ? diag_color_error() : "";
  break;
  case Diag_Warning:
    sev = "warning";
    sev_color = color ? diag_color_warn() : "";
  break;
  default:
    sev = "note";
    sev_color = color ? diag_color_note() : "";
  break;
  }
  Cstr reset = color ? diag_color_reset() : "";

  if (diag->severity == Diag_Note) {
    string_builder_push_cstr(sb, sev_color);
    string_builder_push_cstr(sb, "note");
    string_builder_push_cstr(sb, reset);
    string_builder_push_cstr(sb, ": ");
  }
  else {
    string_builder_push_cstr(sb, sev_color);
    string_builder_push_cstr(sb, sev);
    string_builder_push_cstr(sb, "[");
    string_builder_push_cstr(sb, cstr_from_diag_code(diag->code));
    string_builder_push_cstr(sb, "]");
    string_builder_push_cstr(sb, reset);
    string_builder_push_cstr(sb, ": ");
  }
  diag_render_message(sb, diag);
#if DIAG_SHOW_COMPILER_LOCATION
  if (diag->compiler_file) {
    string_builder_push_cstr(sb, " (compiler: ");
    string_builder_push_cstr(sb, diag->compiler_file);
    string_builder_push_cstr(sb, ":");
    string_builder_push_i64(sb, diag->compiler_line);
    string_builder_push_cstr(sb, ")");
  }
#endif
  string_builder_push_cstr(sb, "\n");
  Cstr caret_color = diag_color_error();
  if (diag->severity == Diag_Warning) caret_color = diag_color_warn();
  else if (diag->severity == Diag_Note) caret_color = diag_color_note();
  diag_render_snippet(sb, diag->loc, NULL, caret_color, color);
}

Cstr diag_render_all(Arena* arena, Diags* diags, B8 color) {
  String_Builder sb = string_builder_begin(arena);
  for (I32 i = 0; i < diags->length; i++) {
    Diag* diag = &diags->base[i];
    if (diag->severity == Diag_Note) continue;
    diag_render_one(&sb, diags, i, color);
    for (I32 j = 0; j < diags->length; j++) {
      if (diags->base[j].severity == Diag_Note && diags->base[j].note_of == i) {
        diag_render_one(&sb, diags, j, color);
      }
    }
  }

  if (diags->limit_hit) {
    string_builder_push_cstr(&sb, color ? diag_color_error() : "");
    string_builder_push_cstr(&sb, "error[P009]");
    string_builder_push_cstr(&sb, color ? diag_color_reset() : "");
    string_builder_push_cstr(&sb, ": too many errors emitted; stopping now\n");
  }
  if (diags->error_count > 0 || diags->warning_count > 0) {
    string_builder_push_i64(&sb, diags->error_count);
    string_builder_push_cstr(&sb, diags->error_count == 1 ? " error, " : " errors, ");
    string_builder_push_i64(&sb, diags->warning_count);
    string_builder_push_cstr(&sb, diags->warning_count == 1 ? " warning\n" : " warnings\n");
  }
  return string_builder_end(&sb).base;
}
