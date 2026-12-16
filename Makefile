CC = gcc

CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g
LDLIBS = -lm

SRC = src
TEST_DIR = tests
BUILD_DIR = build

VECTOR_TEST = $(BUILD_DIR)/test_vector2
PHYSICS_TEST = $(BUILD_DIR)/test_physics
INTEGRATOR_TEST = $(BUILD_DIR)/test_integrator
ORBIT_TEST = $(BUILD_DIR)/test_orbit
MANUOEVRE_TEST = $(BUILD_DIR)/test_manuoevre
HOFFMAN_TEST = $(BUILD_DIR)/test_hoffman
MAIN_EXEC = $(BUILD_DIR)/main
TUI_EXEC = $(BUILD_DIR)/tui_sim

.PHONY: all test main tui clean

all: test

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(VECTOR_TEST): $(TEST_DIR)/test_vector2.c $(SRC)/vector2.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LDLIBS)

$(PHYSICS_TEST): $(TEST_DIR)/test_physics.c $(SRC)/physics.c $(SRC)/vector2.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LDLIBS)

$(INTEGRATOR_TEST): $(TEST_DIR)/test_integrator.c $(SRC)/integrator.c $(SRC)/physics.c $(SRC)/vector2.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LDLIBS)

$(ORBIT_TEST): $(TEST_DIR)/test_orbit.c $(SRC)/orbit.c $(SRC)/vector2.c $(SRC)/physics.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LDLIBS)

$(MANUOEVRE_TEST): $(TEST_DIR)/test_manuoevre.c $(SRC)/manuoevre.c $(SRC)/vector2.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LDLIBS)

$(HOFFMAN_TEST): $(TEST_DIR)/test_hoffman.c $(SRC)/hoffman.c $(SRC)/manuoevre.c $(SRC)/orbit.c $(SRC)/physics.c $(SRC)/vector2.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LDLIBS)
	
$(MAIN_EXEC): $(SRC)/main.c $(SRC)/vector2.c $(SRC)/physics.c $(SRC)/integrator.c $(SRC)/orbit.c $(SRC)/hoffman.c $(SRC)/manuoevre.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LDLIBS)

$(TUI_EXEC): $(SRC)/tui_sim.c $(SRC)/vector2.c $(SRC)/physics.c $(SRC)/integrator.c $(SRC)/orbit.c $(SRC)/hoffman.c $(SRC)/manuoevre.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LDLIBS)

main: $(MAIN_EXEC)
	@echo "\n========== RUNNING ORBITAL SIMULATOR =========="
	@./$(MAIN_EXEC)

tui: $(TUI_EXEC)
	@./$(TUI_EXEC)

test: $(VECTOR_TEST) $(PHYSICS_TEST) $(INTEGRATOR_TEST) $(ORBIT_TEST) $(MANUOEVRE_TEST) $(HOFFMAN_TEST)
	@echo "\n========== VECTOR TESTS =========="
	@./$(VECTOR_TEST)
	@echo "\n========== PHYSICS TESTS =========="
	@./$(PHYSICS_TEST)
	@echo "\n========== INTEGRATOR TESTS =========="
	@./$(INTEGRATOR_TEST)
	@echo "\n========== ORBIT TESTS =========="
	@./$(ORBIT_TEST)
	@echo "\n========== MANUOEVRE TESTS =========="
	@./$(MANUOEVRE_TEST)
	@echo "\n========== HOFFMAN TESTS =========="
	@./$(HOFFMAN_TEST)

clean:
	rm -rf $(BUILD_DIR)
