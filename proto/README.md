# GhostBrowser Protocol Buffer Definitions

This directory contains the IPC (Inter-Process Communication) protocol definitions for GhostBrowser components.

## Overview

GhostBrowser uses Protocol Buffers (protobuf) with gRPC for communication between components:

- **Launcher** ← IPC → **VM Manager** ← IPC → **Guest OS/Browser**
- **Launcher** ← IPC → **Network Proxy**
- **Browser** ← IPC → **Vault**

## Protocol Files

### `vm_manager.proto`
Defines communication between launcher and VM manager:
- VM lifecycle (start, stop, suspend, resume)
- VM status and monitoring
- Input events (keyboard, mouse)
- Framebuffer/screen streaming

### `browser_control.proto`
Defines browser control from host:
- Navigation (URL, back, forward, reload)
- Page information
- JavaScript execution
- AI security analysis

### `network_proxy.proto`
Defines network proxy configuration:
- Proxy mode (Direct, VPN, Tor)
- Connection status
- Traffic statistics
- Domain filtering

### `vault.proto`
Defines encrypted vault operations:
- Vault creation and unlocking
- Data storage and retrieval
- Session management

## Compiling Protocols

### For Rust
```bash
# Run from workspace root
protoc --rust_out=src/proto proto/*.proto
```

### For C++
```bash
# For VM Manager
protoc --cpp_out=components/vm-manager/src proto/*.proto --grpc_out=components/vm-manager/src --plugin=protoc-gen-grpc=`which grpc_cpp_plugin`
```

### For C#
```bash
# For Installer
protoc --csharp_out=components/installer proto/*.proto
```

## Usage Example

```rust
// In Rust component
use ghostbrowser::vm::{VmManagerClient, StartVmRequest, VmConfig};

let mut client = VmManagerClient::connect("http://localhost:50051").await?;

let config = VmConfig {
    memory_mb: 2048,
    cpu_count: 2,
    disk_path: "vm.qcow2".to_string(),
    screen_width: 1280,
    screen_height: 720,
    ..Default::default()
};

let request = StartVmRequest {
    config: Some(config),
};

let response = client.start_vm(request).await?;
```

## Security Considerations

- All IPC connections use local sockets/pipes only
- No network exposure of IPC endpoints
- Session tokens for vault access
- Input validation on all messages
- Rate limiting on sensitive operations

## Version Compatibility

Protocol buffer version: proto3  
gRPC version: Latest stable

Breaking changes to protocols require major version bump.
