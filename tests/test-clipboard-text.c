/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Copyright (C) 2026 mFat
 *
 * Clipboard text through WinPR, in the format frdp_clipboard_text_format()
 * picks. FreeRDP 3.35 made "text/plain" escape every non-ASCII character
 * outside Windows; text from the server must still arrive as UTF-8.
 */
#include <string.h>
#include <winpr/user.h>

#include "frdp-clipboard-text.h"

/* "Local→remote ü ☺ سلام" (Persian), a Windows line break, "123". */
static const char utf8_lf[] =
  "Local\xe2\x86\x92remote \xc3\xbc \xe2\x98\xba \xd8\xb3\xd9\x84\xd8\xa7\xd9\x85\n123";
static const WCHAR utf16_crlf[] = {
  'L', 'o', 'c', 'a', 'l', 0x2192, 'r', 'e', 'm', 'o', 't', 'e', ' ', 0x00fc, ' ',
  0x263a, ' ', 0x0633, 0x0644, 0x0627, 0x0645, '\r', '\n', '1', '2', '3', 0
};

static void
test_server_to_local (void)
{
  wClipboard *c = ClipboardCreate ();
  guint32 text = frdp_clipboard_text_format (c);
  UINT32 size = 0;
  char *out;

  g_assert_true (ClipboardSetData (c, CF_UNICODETEXT, utf16_crlf, sizeof utf16_crlf));
  out = ClipboardGetData (c, text, &size);
  g_assert_nonnull (out);
  /* Some versions count the terminating NUL, some do not. */
  while (size > 0 && out[size - 1] == '\0')
    size--;
  g_assert_cmpmem (out, size, utf8_lf, strlen (utf8_lf));
  free (out);
  ClipboardDestroy (c);
}

static void
test_local_to_server (void)
{
  wClipboard *c = ClipboardCreate ();
  guint32 text = frdp_clipboard_text_format (c);
  UINT32 size = 0;
  WCHAR *out;

  g_assert_true (ClipboardSetData (c, text, utf8_lf, sizeof utf8_lf));
  out = ClipboardGetData (c, CF_UNICODETEXT, &size);
  g_assert_nonnull (out);
  g_assert_cmpmem (out, size, utf16_crlf, sizeof utf16_crlf);
  free (out);
  ClipboardDestroy (c);
}

int
main (int argc, char *argv[])
{
  g_test_init (&argc, &argv, NULL);
  g_test_add_func ("/clipboard-text/server-to-local", test_server_to_local);
  g_test_add_func ("/clipboard-text/local-to-server", test_local_to_server);
  return g_test_run ();
}
