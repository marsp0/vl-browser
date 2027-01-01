#include "modules.h"

#include "text/text.h"
#include "util/time.h"
#include "platform/platform.h"

#include "dom/hash_str.h"

#include "html/tokenizer.h"
#include "html/svg_attr_map.h"
#include "html/ns_constants.h"
#include "html/tag_constants.h"
#include "html/attr_constants.h"
#include "html/named_char_refs.h"
#include "html/svg_tag_constants.h"
#include "html/mathml_tag_constants.h"
#include "html/mathml_attr_constants.h"

#include "css/values.h"
#include "css/properties.h"
#include "css/parser/types.h"
#include "css/tokenizer/tokenizer.h"
#include "css/grammar/color_name_map.h"

void modules_init()
{
    platform_init();
    hash_str_pool_new();

    text_init();
    time_init();

    html_tags_init();
    html_attrs_init();
    html_populate_namespaces();
    html_tokenizer_global_init();
    html_named_char_ref_map_init();

    svg_tags_init();
    svg_attr_map_init();

    mathml_tags_init();
    mathml_attrs_init();

    css_values_init();
    css_properties_init();
    css_parser_types_init();
    css_color_name_map_init();
    css_tokenizer_global_init();
}


void modules_free()
{
    hash_str_pool_free();

    text_free();

    html_tokenizer_global_free();
    html_named_char_ref_map_free();

    css_parser_types_free();
    css_tokenizer_types_free();
    css_tokenizer_global_free();
    platform_free();
}