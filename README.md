# Call Management Backend

A C++ backend application for managing call records, built as part of the DevReady Accelerator.

## Technologies

- C++17
- Crow HTTP Framework
- nlohmann/json
- CMake
- vcpkg

## Features

- Retrieve all non-archived calls
- Retrieve a specific call with its notes
- Archive a call and return the updated call
- Load initial data from JSON files
- Handle HTTP errors with consistent JSON responses
- Repository testing with CTest

## API Endpoints

| Method | Endpoint | Description |
|---|---|---|
| GET | `/calls` | Retrieve all active calls |
| GET | `/calls/{id}` | Retrieve a call with its notes |
| PATCH | `/calls/{id}/archive` | Archive a call and return the updated call with its notes |

## HTTP Status Codes

| Status | Description |
|---|---|
| 200 OK | Successful request |
| 404 Not Found | Call or route not found |
| 405 Method Not Allowed | Unsupported HTTP method |
| 500 Internal Server Error | Unexpected server error |

All API responses use the `application/json` content type.

## Build and Run

Run the following commands from the root directory of the repository.

Configure the project using CMake and vcpkg:

```powershell
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE="C:/path/to/vcpkg/scripts/buildsystems/vcpkg.cmake"
```

Build:

```powershell
cmake --build build --config Debug
```

Run the server:

```powershell
.\build\Debug\call-management-backend.exe
```

The server must be started from the repository root because the application uses relative paths to load the JSON data files.

The API runs at `http://localhost:18080`.

## Example Requests

**200 OK — Get all active calls**

```powershell
curl.exe -i http://localhost:18080/calls
```

**200 OK — Get a specific call**

```powershell
curl.exe -i http://localhost:18080/calls/1
```

**200 OK — Archive a call**

```powershell
curl.exe -i -X PATCH http://localhost:18080/calls/1/archive
```

The endpoint returns the complete updated call, including its notes, with `is_archived` set to `true`.

No request body is required.

**404 Not Found — Call does not exist**

```powershell
curl.exe -i http://localhost:18080/calls/999
```

Expected response:

```json
{"error":"Call not found"}
```

**404 Not Found — Archive a non-existent call**

```powershell
curl.exe -i -X PATCH http://localhost:18080/calls/999/archive
```

Expected response:

```json
{"error":"Call not found"}
```

**404 Not Found — Invalid route parameter**

```powershell
curl.exe -i http://localhost:18080/calls/abc
```

Expected response:

```json
{"error":"Not found"}
```

**405 Method Not Allowed — Unsupported method**

```powershell
curl.exe -i -X POST http://localhost:18080/calls
```

Expected response:

```json
{"error":"Method not allowed"}
```

## Error Handling

HTTP errors are returned as JSON responses with a consistent structure.

Unexpected exceptions during request processing are handled by a global exception handler, which returns:

```json
{"error":"Internal server error"}
```

Startup exceptions are handled separately. An error message is printed to the standard error stream, and the application exits with a non-zero exit code.

## Testing

Build the project and run the repository tests using CTest:

```powershell
ctest --test-dir build -C Debug --output-on-failure
```

The repository tests cover:

- Retrieving an existing call
- Retrieving a non-existent call
- Retrieving calls with and without notes
- Archiving an existing call
- Archiving a non-existent call
- Excluding archived calls from the active calls list

HTTP endpoints and status codes (200, 404, 405) were also manually tested using curl.

## Notes

Call data is loaded from JSON files at startup. Archiving modifies the in-memory repository and is not persisted to the source JSON files.

Restarting the server restores the initial data.