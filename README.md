
# Call Management Backend

A C++ backend application for managing call records, built as part of the DevReady Accelerator.

The application provides a REST API for retrieving and archiving calls, accessing associated notes, and handling HTTP errors through consistent JSON responses. It includes automated testing, Docker containerization, and a Continuous Integration and Continuous Delivery pipeline using GitHub Actions.

## Technologies

- **C++17** — Core programming language, providing strong typing and efficient execution.
- **Crow** — Lightweight C++ HTTP framework for building REST APIs.
- **nlohmann/json** — JSON parsing and serialization.
- **libcurl** — HTTP requests for automated API testing.
- **CMake** — Build configuration and project management.
- **vcpkg** — Dependency installation and management.
- **CTest** — Automated repository test execution.
- **GitHub Actions** — Continuous Integration and Continuous Delivery.
- **Docker** — Application containerization and portable execution.
- **GitHub Container Registry (GHCR)** — Storage and distribution of Docker images.

## Features

- Retrieve all non-archived calls
- Retrieve a specific call with its notes
- Archive a call and return the updated call
- Load initial data from JSON files
- Handle HTTP errors with consistent JSON responses
- Separation of data models, repository logic and HTTP routes
- Automated repository unit tests
- Automated HTTP API tests
- Continuous Integration with GitHub Actions
- Automated dependency installation and compilation
- Docker-based application execution
- Automated Docker image building and publishing configuration
- Continuous Delivery through GitHub Container Registry

## Prerequisites

Before building the project on Windows, make sure the following tools are installed:

- Git
- CMake 3.20 or later
- Visual Studio or Visual Studio Build Tools with C++ support
- vcpkg

The required C++ libraries are declared in the `vcpkg.json` manifest file:

- Crow
- nlohmann-json
- curl

These dependencies are installed automatically during CMake configuration through vcpkg manifest mode.

Alternatively, the application can be built and executed using Docker without installing the C++ development tools locally.

## Installation

Clone the repository:

```powershell
git clone https://github.com/billkiou/DevReady.git
cd DevReady
```

If vcpkg is not already installed, clone it into a separate directory and run its bootstrap script:

```powershell
git clone https://github.com/microsoft/vcpkg.git C:/vcpkg
C:/vcpkg/bootstrap-vcpkg.bat
```

## Build and Run

Run the following commands from the root directory of the repository.

Configure the project using CMake and vcpkg:

```powershell
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE="C:/vcpkg/scripts/buildsystems/vcpkg.cmake" -DVCPKG_TARGET_TRIPLET=x64-windows
```

Adjust the vcpkg path according to your local installation.

Build:

```powershell
cmake --build build --config Debug
```

The build generates three executables:

- `call-management-backend.exe`
- `call-management-tests.exe`
- `call-management-api-tests.exe`

Run the server:

```powershell
.\build\Debug\call-management-backend.exe
```

The server must be started from the repository root because the application uses relative paths to load the JSON data files.

The API runs at `http://localhost:18080`.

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

The project includes 13 automated test functions covering repository logic and HTTP API behavior.

Tests use the standard C++ `assert` macro to validate expected results.

The project must be built in Debug configuration to ensure that assertions remain enabled.

### Repository Unit Tests

Repository tests validate the application logic independently of the HTTP server.

Each test creates its own repository instance to avoid sharing modified data between tests.

Run the repository tests using CTest:

```powershell
ctest --test-dir build -C Debug --output-on-failure
```

The repository tests cover:

- Retrieving a non-existent call
- Retrieving a call without notes
- Retrieving a call with its associated notes
- Archiving an existing call
- Archiving a non-existent call
- Excluding archived calls from the active calls list

Expected result:

```text
100% tests passed out of 1
```

CTest reports one registered test executable, which contains six individual test functions.

### HTTP API Tests

HTTP API tests use libcurl to send requests to the running backend server and validate HTTP status codes and JSON responses.

The API tests cover:

| Test | Expected Result |
|---|---|
| GET `/calls` | 200 OK — Active calls returned |
| GET `/calls/1` | 200 OK — Call returned with its notes |
| GET `/calls/999` | 404 Not Found |
| PATCH `/calls/1/archive` | 200 OK — Call archived and excluded from active calls |
| PATCH `/calls/999/archive` | 404 Not Found |
| GET `/invalid` | 404 Not Found |
| POST `/calls` | 405 Method Not Allowed |

Start the backend server in one terminal:

```powershell
.\build\Debug\call-management-backend.exe
```

Open a second terminal from the repository root and run:

```powershell
.\build\Debug\call-management-api-tests.exe
```

Expected result:

```text
All API tests passed!
```

The archive test modifies the in-memory data. Restart the backend server before each execution of the API test suite to ensure a consistent initial state.

## Continuous Integration

The project uses GitHub Actions to automatically build and test the application.

The CI workflow is defined in:

```text
.github/workflows/ci.yml
```

The pipeline is triggered automatically on:

- Git pushes
- Pull requests

The `build-and-test` job runs on a Windows runner and performs the following steps:

1. Checkout the repository.
2. Set up vcpkg.
3. Configure CMake and install dependencies.
4. Build the project in Debug configuration.
5. Execute repository unit tests using CTest.
6. Start the backend server.
7. Execute automated HTTP API tests.
8. Stop the backend server.

If the build or any test fails, the pipeline reports a failure.

The backend server is stopped after testing, even if a previous step fails.

Pipeline execution results and logs are available in the Actions tab of the GitHub repository.

## Docker

The application can be built and executed inside a Docker container without installing the C++ development tools locally.

Docker must be installed and running.

The Docker configuration consists of two files:

- `Dockerfile` — Defines the Linux environment, installs the required dependencies, builds the application and starts the backend server.
- `.dockerignore` — Excludes unnecessary local files from the Docker build context.

### Build the Docker Image

From the repository root, execute:

```powershell
docker build -t call-management-backend .
```

This command creates a Docker image containing the compiled application and its dependencies.

### Run the Docker Container

Make sure no other server or container is using port 18080.

```powershell
docker run --rm --name call-management -p 127.0.0.1:18080:18080 call-management-backend
```

The container runs the backend server and makes the API accessible locally at:

```text
http://localhost:18080
```

Binding the port to `127.0.0.1` restricts access to the local machine.

### Verify the API

Open a second terminal and execute:

```powershell
curl.exe http://localhost:18080/calls
```

The API should return a JSON response containing all active calls.

The Docker image build, container execution and GET `/calls` endpoint have been successfully verified locally.

### Stop the Container

```powershell
docker stop call-management
```

The container is automatically removed when stopped because it was started with the `--rm` option.

## Continuous Delivery

The GitHub Actions workflow includes a Continuous Delivery job named `publish-docker-image`.

This job runs on an Ubuntu runner and depends on the successful completion of the `build-and-test` job.

The delivery process consists of the following steps:

1. Complete the build and automated tests successfully.
2. Verify that the workflow was triggered by a push to the `main` branch.
3. Checkout the repository.
4. Authenticate with GitHub Container Registry using the GitHub Actions token.
5. Build the Docker image.
6. Publish the image to GitHub Container Registry.

The configured Docker image location is:

```text
ghcr.io/billkiou/call-management-backend:latest
```

### Pipeline Behavior

| Event | Build and Test | Docker Image Publishing |
|---|---|---|
| Push to a development branch | Yes | No |
| Pull request | Yes | No |
| Push or merge to main | Yes | Yes, if tests pass |
| Build or test failure | Failed | No |

This approach ensures that Docker images are published only after the application has successfully passed the automated build and testing process on the main branch.

The pipeline prepares the application for distribution without automatically deploying it to a public server.

Docker image publishing and package visibility will be verified after merging into `main`.

## Known Limitations

- Call data is loaded from JSON files at startup.
- Archiving modifies the in-memory repository and is not persisted to the source JSON files.
- Restarting the server restores the initial data.
- The application does not currently use a persistent database.
- The API test suite requires a running backend server.
- Authentication and authorization are not currently implemented.
- Continuous Delivery is configured, but automated server deployment is not implemented.
