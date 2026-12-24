# Security model

Phase 1 is a local, unprivileged desktop GUI. It opens no listener, ships no credentials, performs no telemetry, and executes no UI-supplied command. Media entries, sources, Wi-Fi, volume, picture, storage, and power are in-memory simulations. The telemetry control is a demo preference with no collector.

The service contracts mark the future privilege boundary. A Linux implementation should keep the GUI unprivileged and put narrowly scoped hardware operations in separate services with authenticated IPC and explicit authorization. Validate input identifiers and numeric ranges at both frontend and service boundaries. Do not expose generic command execution. Restrict filesystem paths to approved media roots and prevent traversal when real media support is added.

Third-party applications require per-app identities, sandboxed processes, constrained filesystem and device access, an explicit permission manifest, and an audited lifecycle manager. Update packages require signature verification, rollback protection, atomic installation, and recovery design before deployment. Signing keys must remain outside source control. No firmware flashing or secure boot bypass belongs in this phase.
