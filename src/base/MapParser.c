#include "base/Map.h"

#include <ctype.h>

typedef enum ParserReturn {
	PARSER_ERROR,
	PARSER_SUCCESS,
	PARSER_ADVANCE,
	PARSER_EMPTY_STRING
} ParserReturn;

typedef struct Parser {
	const char *entity_str;
	const size_t len;

	size_t pos;
} Parser;

static void Parser_SkipWhitespace(Parser *parser);
static char Parser_GetChar(Parser *parser);
static void Parser_Advance(Parser *parser);
static ParserReturn Parser_ParseEntity(Parser *parser, Map *map);
static ParserReturn Parser_ParseKeyValue(Parser *parser, Map *map);
static ParserReturn Parser_ParseString(Parser *parser, Map *map, size_t *str_index);

bool Map_ParseEntityString(Map *map, const char *entity_str) {
	Parser parser = {
		.entity_str = entity_str,
		.len = strlen(entity_str),
		.pos = 0
	};

	ParserReturn ret;

	while((ret = Parser_ParseEntity(&parser, map)) == PARSER_SUCCESS);

	if(ret == PARSER_ERROR) return false;

	return true;
}

static void Parser_SkipWhitespace(Parser *parser) {
	while(isspace(Parser_GetChar(parser))) {
		Parser_Advance(parser);
	}
}

static char Parser_GetChar(Parser *parser) {
	if(parser->pos >= parser->len) return '\0';

	return parser->entity_str[parser->pos];
}

static void Parser_Advance(Parser *parser) {
	parser->pos++;
}

static ParserReturn Parser_ParseEntity(Parser *parser, Map *map) {
	Parser_SkipWhitespace(parser);
	if(Parser_GetChar(parser) != '{') {
		return PARSER_ADVANCE;
	}
	Parser_Advance(parser);

	MapEntityDef *def = &Arena_PushUnitialized(map->entities);
	def->pair_start = Arena_Size(map->kvpairs);
	def->num_pairs = 0;

	ParserReturn ret;

	while((ret = Parser_ParseKeyValue(parser, map)) == PARSER_SUCCESS);

	if(ret == PARSER_ERROR) return PARSER_ERROR;

	Parser_SkipWhitespace(parser);
	if(Parser_GetChar(parser) != '}') {
		return PARSER_ERROR;
	}
	Parser_Advance(parser);

	def->num_pairs = Arena_Size(map->kvpairs) - def->pair_start;

	return PARSER_SUCCESS;
}

static ParserReturn Parser_ParseKeyValue(Parser *parser, Map *map) {
	Parser_SkipWhitespace(parser);

	if(Parser_GetChar(parser) != '"') return PARSER_ADVANCE;

	ParserReturn ret;
	size_t key_index, value_index;

	if(Parser_ParseString(parser, map, &key_index) != PARSER_SUCCESS) {
		return PARSER_ERROR;
	}

	if((ret = Parser_ParseString(parser, map, &value_index)) == PARSER_ERROR) {
		return PARSER_ERROR;
	}

	if(ret == PARSER_EMPTY_STRING) {
		return PARSER_SUCCESS;
	}

	MapKeyValue kv = {
		.key = key_index,
		.value = value_index
	};

	Arena_Push(map->kvpairs, kv);

	return PARSER_SUCCESS;
}

static ParserReturn Parser_ParseString(Parser *parser, Map *map, size_t *str_index) {
	Parser_SkipWhitespace(parser);

	if(Parser_GetChar(parser) != '"') {
		return PARSER_ADVANCE;
	}

	Parser_Advance(parser);

	size_t start = parser->pos;
	char ch;

	while((ch = Parser_GetChar(parser)) != '"') {
		if(ch == '\0') return PARSER_ERROR;
		Parser_Advance(parser);
	}

	Parser_Advance(parser);

	size_t end = parser->pos - 1;

	if(start == end) return PARSER_EMPTY_STRING;

	*str_index = StringArena_InsertN(
					&map->string_arena,
					parser->entity_str + start,
					end - start
					);
	
	return PARSER_SUCCESS;
}
