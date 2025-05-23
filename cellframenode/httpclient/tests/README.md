# HttpClient Unit Tests

This directory contains unit tests for the HttpClient class. The tests are divided into three types:

1. **Integration Tests** (`HttpClientTest.cpp`) - Tests that verify functionality against the real httpbin.org server
2. **Mock Tests** (`HttpClientMockTest.cpp`) - Tests that use mocked dap_client API functions to verify the behavior without network dependency (still requires dap-sdk)
3. **Standalone Tests** (`HttpClientStandaloneTest.cpp`) - Fully standalone tests that don't require dap-sdk at all

## Running Tests

To build and run the tests:

1. Enable test build in CMake:
   ```
   # For regular tests (requires dap-sdk)
   cmake -DBUILD_HTTPCLIENT_TESTS=ON ..
   
   # For standalone tests (no dap-sdk dependencies)
   cmake -DBUILD_HTTPCLIENT_STANDALONE_TESTS=ON ..
   ```

2. Build the tests:
   ```
   # Regular tests
   make httpclient_tests httpclient_mock_tests
   
   # Standalone tests
   make httpclient_standalone_test
   ```

3. Run the tests:
   ```
   # Run integration tests (requires internet)
   ./httpclient_tests
   
   # Run mock tests (works offline but requires dap-sdk)
   ./httpclient_mock_tests
   
   # Run standalone tests (works offline, no dap-sdk required)
   ./httpclient_standalone_test
   
   # Or run all tests with CTest
   ctest
   ```

## Test Coverage

### Integration Tests (HttpClientTest)

These tests require an internet connection and test against httpbin.org:

- Basic construction and property setting
- HTTP GET requests
- HTTP POST requests with JSON data
- HTTP PUT requests
- HTTP DELETE requests
- Custom headers handling
- Error handling for non-existent hosts

### Mock Tests (HttpClientMockTest)

These tests use mocked C functions to test the HttpClient class without requiring an internet connection:

- Correct parameter passing to dap_client_http API
- HTTP method selection (GET, POST, PUT, DELETE)
- Request data and content type handling
- Custom headers handling
- Connection timeout setting

### Standalone Tests (HttpClientStandaloneTest)

These tests are completely standalone and don't require dap-sdk:

- Constructor behavior
- Property setters
- HTTP method handling (GET, POST)
- Headers processing
- Callback execution

## Test Requirements

- Qt6 Test module
- Internet connection (for integration tests only)
- dap-sdk (for integration and mock tests)
- No special requirements for standalone tests

## Understanding Test Output

The test output will show each test case execution with pass/fail status. Failures will include detailed information about the expected vs. actual values.

Example output:
```
********* Start testing of HttpClientStandaloneTest *********
Config: Using QtTest library 6.2.4, Qt 6.2.4 (x86_64-little_endian-lp64 shared (dynamic) release build; by GCC 11.2.0)
PASS   : HttpClientStandaloneTest::initTestCase()
PASS   : HttpClientStandaloneTest::testConstructor()
PASS   : HttpClientStandaloneTest::testSetters()
PASS   : HttpClientStandaloneTest::testGetRequest()
PASS   : HttpClientStandaloneTest::testPostRequest()
PASS   : HttpClientStandaloneTest::testHeaders()
PASS   : HttpClientStandaloneTest::cleanupTestCase()
Totals: 7 passed, 0 failed, 0 skipped, 0 blacklisted, 0ms
********* Finished testing of HttpClientStandaloneTest *********
```

## Notes for Test Maintainers

- Integration tests use `httpbin.org` for HTTP request testing. If this service becomes unavailable, tests will fail.
- Test timeout is set to 5000ms (5 seconds) by default, which should be enough for most connections.
- For slow connections, you may need to increase the timeout in `waitForResponse()`.
- Error handling test uses a non-existent host to trigger DNS resolution errors.
- Mock tests don't require any network connection but still need dap-sdk for includes.
- Standalone tests are fully independent and should be preferred for CI/CD pipelines.

## How the Tests Work

### Integration Tests
Connect to real HTTP services and verify functional behavior.

### Mock Tests 
The mock tests work by replacing the C functions from dap-sdk with test doubles:
1. `dap_client_http_set_connect_timeout_ms` - Records the timeout value
2. `dap_client_http_request` - Records all parameters and simulates a successful HTTP response

### Standalone Tests
These tests include their own minimal HttpClient implementation and mocks:
1. No dap-sdk headers are included
2. Both the HttpClient class and DAP functions are defined in the test file
3. Tests verify the same functionality but without external dependencies

## Troubleshooting Test Failures

If you encounter issues with the tests:

1. Start with the standalone tests, as they have the fewest dependencies
2. If standalone tests pass but others fail, check dap-sdk setup
3. For integration tests, verify internet connectivity and httpbin.org availability 