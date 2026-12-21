#include "umapinfo.h"

#include "lexical.h"

cc_bool UMapInfo_Apply(UMapInfo* const umapinfo, const char* const data, const size_t data_size)
{
	yyscan_t flex_state;
	UMapInfoState state;
	int parse_result;
	YY_BUFFER_STATE buffer;

#if UMAPINFO_DEBUG
	umapinfo_debug = 1;
#endif

	if (umapinfo_lex_init(&flex_state) != 0)
		return cc_false;

	buffer = umapinfo__scan_bytes(data, data_size, flex_state);
	umapinfo__switch_to_buffer(buffer, flex_state);
	parse_result = umapinfo_parse(flex_state, umapinfo, &state);
	umapinfo__delete_buffer(buffer, flex_state);

	umapinfo_lex_destroy(flex_state);

	/* Out of memory. */
	switch (parse_result)
	{
		case 0:
			/* Success. */
			return cc_true;

		case 1:
			/* Parse error. */
			return cc_false;

		case 2:
			/* Out of memory. */
			return cc_false;

		default:
			/* Unknown error. */
			return cc_false;
	}
}
