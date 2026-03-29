#include "guid.h"

#include <string.h>

Guid guid_create(const char* text)
{
	uint32_t crc = 0xFFFFFFFF;
	const uint32_t n = strlen(text);

	for (uint32_t i = 0; i < n; i++) {
		char ch = text[i];
		for (size_t j = 0; j < 8; j++) {
			const uint32_t b = (ch ^ crc) & 1;
			crc >>= 1;
			if (b) crc = crc ^ 0xEDB88320;
			ch >>= 1;
		}
	}

	return ~crc;
}