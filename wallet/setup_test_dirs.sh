#!/bin/bash

# Get the script directory
SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"

# List of directories to set up tests in
DIRS=(
    "Helpers"
    "handlers"
    "TransactionQueue"
    "NotifyController"
    "serviceClient"
    "SDKInterface"
    "DapConfigManager"
    "autocomplete"
    "TransactionAssistent"
    "DataManager"
)

# Helper function to copy and update CMakeLists.txt
copy_and_update_cmake() {
    local src_dir="$1"
    local dst_dir="$2"
    local module_name="$3"
    
    cp "$src_dir/CMakeLists.txt" "$dst_dir/CMakeLists.txt"
    
    # Update the library name in the copied CMakeLists.txt
    sed -i "s/dap-wallet-helpers/dap-wallet-${module_name}/g" "$dst_dir/CMakeLists.txt"
    sed -i "s|cellframe-ui-sdk/wallet/Helpers|cellframe-ui-sdk/wallet/${module_name}|g" "$dst_dir/CMakeLists.txt"
}

# Copy test files from Helpers to other directories
for dir in "${DIRS[@]}"; do
    if [ "$dir" != "Helpers" ]; then  # Skip Helpers as it's our template
        TEST_DIR="$SCRIPT_DIR/$dir/Test"
        echo "Setting up tests in $TEST_DIR"
        
        # Create Test directory if it doesn't exist
        mkdir -p "$TEST_DIR/TestValidator"
        
        # Copy and update CMakeLists.txt
        copy_and_update_cmake "$SCRIPT_DIR/Helpers/Test" "$TEST_DIR" "$dir"
    fi
done

echo "Test directories have been set up successfully!" 