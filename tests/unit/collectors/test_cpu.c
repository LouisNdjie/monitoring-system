#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>

#include "../../../include/linux_monitor/collectors/cpu.h"

static void test_getCpuName(void **state) {
    (void) state; // Unused variable

    char* cpuName = getCpuName();
    assert_non_null(cpuName);
    printf("CPU Name: %s\n", cpuName);
    free(cpuName);
}

static void test_getCpuCores(void **state) {
    (void) state; // Unused variable

    unsigned int cores = getCpuCores();
    assert_true(cores > 0);
    printf("CPU Cores: %u\n", cores);
}

static void test_getCpuThreads(void **state) {
    (void) state; // Unused variable

    unsigned int threads = getCpuThreads();
    assert_true(threads > 0);
    printf("CPU Threads: %u\n", threads);
}

static void test_getCpuBaseFrequency(void **state) {
    (void) state; // Unused variable

    float frequency = getCpuBaseFrequency();
    assert_true(frequency > 0.0f);
    printf("CPU Base Frequency: %.2f MHz\n", frequency);
}

static void test_isVirtualizationSupported(void **state) {
    (void) state; // Unused variable

    bool virtualization = isVirtualizationSupported();
    printf("Virtualization Supported: %s\n", virtualization ? "Yes" : "No");
}

static void test_levelOfCache(void **state) {
    (void) state; // Unused variable

    unsigned int cacheLevel = levelOfCache();
    assert_true(cacheLevel > 0);
    printf("CPU Cache Level: %u\n", cacheLevel);
}

static void test_memoryOfCache(void **state) {
    (void) state; // Unused variable

    float cacheMemory = memoryOfCache();
    assert_true(cacheMemory > 0.0f);
    printf("CPU Cache Memory: %.2f KB\n", cacheMemory);
}

static void test_getCpuProcessCount(void **state) {
    (void) state; // Unused variable

    unsigned int processCount = getCpuProcessCount();
    assert_true(processCount > 0);
    printf("CPU Process Count: %u\n", processCount);
}

static void test_getCpuSocketCount(void **state) {
    (void) state; // Unused variable

    unsigned int socketCount = getCpuSocketCount();
    assert_true(socketCount > 0);
    printf("CPU Socket Count: %u\n", socketCount);
}

static void test_getCpuConstant(void **state) {
    (void) state; // Unused variable

    CpuStat cpuStat;
    int result = getCpuConstant(&cpuStat);
    assert_int_equal(result, 0);
    printf("CPU Constant Stats - User: %lu, System: %lu, Idle: %lu\n", cpuStat.user, cpuStat.system, cpuStat.idle);
}

static void test_getCpuAllInfo(void **state) {
    (void) state; // Unused variable

    CpuInfo cpuInfo;
    int result = getCpuAllInfo(&cpuInfo);
    assert_int_equal(result, 0);
    printf("CPU Info - Name: %s, Cores: %u, Threads: %u, Base Frequency: %.2f MHz\n",
           cpuInfo.name, cpuInfo.cores, cpuInfo.threads, cpuInfo.baseFrequency);
    free(cpuInfo.name); // Free the allocated memory for CPU name
}


static void test_getCpuCoreStats(void **state) {
    (void) state;
    CpuStat stats[256];
    size_t count = 0;

    assert_int_equal(getCpuCoreStats(stats, 256, &count), 0);
    assert_true(count > 0 && count <= 256);

    // Avec une seule case, un seul coeur doit être lu
    assert_int_equal(getCpuCoreStats(stats, 1, &count), 0);
    assert_int_equal(count, 1);
}

static void test_getCpuCoreStats_invalid(void **state) {
    (void) state;
    CpuStat stats[1];
    size_t count = 0;

    assert_int_equal(getCpuCoreStats(NULL, 1, &count), -1);
    assert_int_equal(getCpuCoreStats(stats, 1, NULL), -1);
    assert_int_equal(getCpuCoreStats(stats, 0, &count), -1);
}
int main(void)
{
   const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_getCpuName),
        cmocka_unit_test(test_getCpuCores),
        cmocka_unit_test(test_getCpuThreads),
        cmocka_unit_test(test_getCpuBaseFrequency),
        cmocka_unit_test(test_isVirtualizationSupported),
        cmocka_unit_test(test_levelOfCache),
        cmocka_unit_test(test_memoryOfCache),
        cmocka_unit_test(test_getCpuProcessCount),
        cmocka_unit_test(test_getCpuSocketCount),
        cmocka_unit_test(test_getCpuConstant),
        cmocka_unit_test(test_getCpuAllInfo),
        cmokcka_unit_test(test_getCpuCoreStats),
        cmocka_unit_test(test_getCpuCoreStats_invalid)
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}