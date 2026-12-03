Import("env")
print("=== build_lib.py WAS TRIGGERED ===")
# Replace default firmware.elf target with static library build only
lib = env.BuildLibrary("$BUILD_DIR/T12Sensors", "$PROJECT_SRC_DIR")