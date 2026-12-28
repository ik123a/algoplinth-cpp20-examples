// Companion to: https://algoplinth.pages.dev/learn/cpp/cpp-virtual-inheritance-diamond/
// Compile: g++ -std=c++20 -Wall -Wextra -Wpedantic diamond_virtual_inheritance.cpp -o diamond_virtual_inheritance

#include <iostream>

struct DeviceBase {
    int id = 0;
    explicit DeviceBase(int device_id) : id(device_id) {}
};

// Trap: non-virtual diamond duplicates DeviceBase twice inside NonVirtualCombo.
struct NonVirtualScanner : public DeviceBase {
    explicit NonVirtualScanner(int id) : DeviceBase(id) {}
};

struct NonVirtualPrinter : public DeviceBase {
    explicit NonVirtualPrinter(int id) : DeviceBase(id) {}
};

struct NonVirtualCombo : public NonVirtualScanner, public NonVirtualPrinter {
    NonVirtualCombo(int scanner_id, int printer_id)
        : NonVirtualScanner(scanner_id), NonVirtualPrinter(printer_id) {}
};

// Fix 1: virtual inheritance collapses DeviceBase into a single shared subobject.
struct VirtualScanner : public virtual DeviceBase {
    explicit VirtualScanner(int id) : DeviceBase(id) {}
};

struct VirtualPrinter : public virtual DeviceBase {
    explicit VirtualPrinter(int id) : DeviceBase(id) {}
};

struct VirtualCombo : public VirtualScanner, public VirtualPrinter {
    // Most-derived class initializes the virtual base directly; the base
    // initializers written in VirtualScanner/VirtualPrinter are skipped here.
    explicit VirtualCombo(int shared_id)
        : DeviceBase(shared_id), VirtualScanner(101), VirtualPrinter(202) {}
};

// Fix 2 (usually simplest): composition instead of diamond inheritance.
struct ScannerPart {
    int dpi = 600;
};

struct PrinterPart {
    int ppm = 24;
};

struct ComposedCombo {
    DeviceBase core;
    ScannerPart scanner;
    PrinterPart printer;
};

int main() {
    std::cout << "=== Trap: non-virtual diamond duplicates base subobject ===\n";
    NonVirtualCombo bad(1, 2);
    // bad.id is ambiguous and fails to compile; qualifiers are required:
    const DeviceBase* via_scanner = static_cast<const NonVirtualScanner*>(&bad);
    const DeviceBase* via_printer = static_cast<const NonVirtualPrinter*>(&bad);
    std::cout << "via_scanner addr: " << via_scanner << " (id=" << bad.NonVirtualScanner::id << ")\n";
    std::cout << "via_printer addr: " << via_printer << " (id=" << bad.NonVirtualPrinter::id << ")\n";
    std::cout << "Same DeviceBase subobject? " << (via_scanner == via_printer ? "YES" : "NO (duplicate!)") << '\n';

    std::cout << "\n=== Fix 1: virtual inheritance shares one DeviceBase ===\n";
    VirtualCombo good(42);
    const DeviceBase* v_via_scanner = static_cast<const VirtualScanner*>(&good);
    const DeviceBase* v_via_printer = static_cast<const VirtualPrinter*>(&good);
    std::cout << "v_via_scanner addr: " << v_via_scanner << " (id=" << good.id << ")\n";
    std::cout << "v_via_printer addr: " << v_via_printer << " (id=" << good.id << ")\n";
    std::cout << "Same DeviceBase subobject? " << (v_via_scanner == v_via_printer ? "YES" : "NO") << '\n';
    std::cout << "Virtual base initialized by most-derived class (expected 42): " << good.id << '\n';

    std::cout << "\n=== Size comparison (virtual base adds pointer/offset overhead) ===\n";
    std::cout << "sizeof(DeviceBase)      = " << sizeof(DeviceBase) << " bytes\n";
    std::cout << "sizeof(NonVirtualCombo) = " << sizeof(NonVirtualCombo) << " bytes\n";
    std::cout << "sizeof(VirtualCombo)    = " << sizeof(VirtualCombo) << " bytes\n";

    std::cout << "\n=== Fix 2: composition (no ambiguity, no vbase overhead) ===\n";
    ComposedCombo composed{DeviceBase{99}, {1200}, {30}};
    std::cout << "sizeof(ComposedCombo)   = " << sizeof(ComposedCombo)
              << " bytes, core.id=" << composed.core.id
              << ", dpi=" << composed.scanner.dpi
              << ", ppm=" << composed.printer.ppm << '\n';
    return 0;
}
