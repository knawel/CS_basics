# 00: Warm-up (done ✅)

The first three days of the original plan, as ESP-IDF projects:

| Folder | Topic |
|---|---|
| `day1_hello` | ESP-IDF setup, `app_main`, `ESP_LOGI`, `vTaskDelay` |
| `day2_split_files` | splitting code into `.c` / `.h`, include guards |
| `day3_pointers` | `&`, `*`, modifying through a pointer, `%p` |

Build any of them with `idf.py set-target esp32 build flash monitor`. Each has a
devcontainer for Linux (USB passthrough doesn't work in Docker Desktop on macOS;
see docs/setup.md §5). `day1_hello/.vscode/settings.json` contains paths from a
Linux machine. Adjust or delete it on the Mac.

These stay as they are. The course continues with [Phase 1](../01_memory/).
