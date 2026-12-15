// SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception

import CryptoKit
import Darwin
import Foundation

// Isolated owned-PE control. The caller supplies the already admitted Lab
// drive_c and uses reportID as the native Wine report identity.
final class LabWindowsExitFixture {
    struct ChildTerminal: Equatable {
        let parentPID: UInt32
        let childPID: UInt32
        let exitCode: UInt32
    }

    private static let parentName = "ideck-owned-parent.exe"
    private static let childName = "ideck-owned-child.exe"
    private static let receiptName = "ideck-child-terminal.bin"
    private static let parentHash = "552d6fc6c0527bfd3c539dee39e9a774388a93196027ee5253361c5b9fd1d13f"
    private static let childHash = "a3e82d4302bbd5762d0454a1adea34bfbedf8b0d5ee2f86594124302f87729d8"
    let reportID: UUID
    let windowsExecutable: String
    private let directory: Int32

    convenience init(drive: URL, parent: Data, child: Data, reportID: UUID = UUID()) throws {
        try self.init(drive: drive, parent: parent, child: child, reportID: reportID,
                      parentHash: Self.parentHash, childHash: Self.childHash)
    }

    private init(drive: URL, parent: Data, child: Data, reportID: UUID,
                 parentHash: String, childHash: String) throws {
        let drive = drive.standardizedFileURL
        guard drive.isFileURL, drive.resolvingSymlinksInPath().path == drive.path,
              Self.matchesHash(parent, parentHash), Self.matchesHash(child, childHash) else {
            throw POSIXError(.EINVAL)
        }
        let driveFD = open(drive.path, O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC)
        guard driveFD >= 0 else { throw Self.ioError() }
        defer { close(driveFD) }
        let name = "ideck-owned-handle-" + reportID.uuidString.lowercased()
        guard mkdirat(driveFD, name, 0o700) == 0 else { throw Self.ioError() }
        let folder = openat(driveFD, name, O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC)
        guard folder >= 0 else { throw Self.ioError() }
        do {
            try Self.stage(parent, Self.parentName, in: folder)
            try Self.stage(child, Self.childName, in: folder)
        } catch {
            close(folder)
            throw error
        }
        self.directory = folder
        self.reportID = reportID
        self.windowsExecutable = "C:\\" + name + "\\" + Self.parentName
    }

    deinit { close(directory) }

    // The private prefix seeder must preserve the original directory and both
    // immutable fixture files before the typed native launch can use its path.
    func stagedPathMatches(directoryIn prefix: URL) -> Bool {
        let folder = prefix.appendingPathComponent("drive_c/ideck-owned-handle-" + reportID.uuidString.lowercased())
        guard folder.resolvingSymlinksInPath().path == folder.path else { return false }
        var original = stat(), current = stat()
        guard fstat(directory, &original) == 0, lstat(folder.path, &current) == 0,
              original.st_dev == current.st_dev, original.st_ino == current.st_ino else { return false }
        for (name, hash) in [(Self.parentName, Self.httpParentHash), (Self.childName, Self.httpChildHash)] {
            let path = folder.appendingPathComponent(name)
            var info = stat()
            guard lstat(path.path, &info) == 0, info.st_mode & S_IFMT == S_IFREG,
                  info.st_size > 0, info.st_size <= 1_048_576,
                  let bytes = try? Data(contentsOf: path), Self.matchesHash(bytes, hash) else { return false }
        }
        return true
    }


    // A returned frame is from this directory and contains a Windows child
    // observation. Matching Wine generation/join and foreground still belong
    // to the caller. This reader never treats a file as a license or gameplay.
    func readChildTerminal() throws -> ChildTerminal? {
        let fd = openat(directory, Self.receiptName, O_RDONLY | O_NONBLOCK | O_NOFOLLOW | O_CLOEXEC)
        guard fd >= 0 else {
            if errno == ENOENT { return nil }
            throw Self.ioError()
        }
        defer { close(fd) }
        var before = stat()
        guard fstat(fd, &before) == 0 else { throw Self.ioError() }
        guard (before.st_mode & S_IFMT) == S_IFREG, before.st_uid == geteuid(),
              before.st_nlink == 1, before.st_size == 20 else { throw POSIXError(.EINVAL) }
        var bytes = [UInt8](repeating: 0, count: 20)
        let count = bytes.withUnsafeMutableBytes { read(fd, $0.baseAddress, $0.count) }
        if count < 0 { throw Self.ioError() }
        guard count == bytes.count else { throw POSIXError(.EIO) }

        var after = stat()
        guard fstatat(directory, Self.receiptName, &after, AT_SYMLINK_NOFOLLOW) == 0 else {
            throw Self.ioError()
        }
        guard (after.st_mode & S_IFMT) == S_IFREG, before.st_dev == after.st_dev,
              before.st_ino == after.st_ino, before.st_nlink == after.st_nlink,
              before.st_size == after.st_size, before.st_ctimespec.tv_sec == after.st_ctimespec.tv_sec,
              before.st_ctimespec.tv_nsec == after.st_ctimespec.tv_nsec else { throw POSIXError(.ESTALE) }

        func word(_ at: Int) -> UInt32 {
            UInt32(bytes[at]) | UInt32(bytes[at + 1]) << 8
                | UInt32(bytes[at + 2]) << 16 | UInt32(bytes[at + 3]) << 24
        }
        let parent = word(8), child = word(12), exit = word(16)
        guard word(0) == 0x484b4449, word(4) == 1, parent != 0, child != 0, parent != child,
              exit != 259 else { throw POSIXError(.EINVAL) }
        return ChildTerminal(parentPID: parent, childPID: child, exitCode: exit)
    }

    private static func matchesHash(_ bytes: Data, _ expected: String) -> Bool {
        bytes.count <= 1_048_576 &&
            SHA256.hash(data: bytes).map { String(format: "%02x", $0) }.joined() == expected
    }

    private static func stage(_ bytes: Data, _ name: String, in directory: Int32) throws {
        let fd = openat(directory, name, O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW | O_CLOEXEC, 0o600)
        guard fd >= 0 else { throw ioError() }
        let count = bytes.withUnsafeBytes { write(fd, $0.baseAddress, $0.count) }
        let writeError = count < 0 ? ioError() : POSIXError(.EIO)
        let closed = close(fd)
        guard count == bytes.count else { throw writeError }
        guard closed == 0 else { throw ioError() }
    }

    private static func ioError() -> POSIXError {
        POSIXError(POSIXErrorCode(rawValue: errno) ?? .EIO)
    }
}


extension LabWindowsExitFixture {
    private static let httpParentHash = "15139fd7d2274816c3acd67be75a829e65dcb0e4759333570c70bbad4143bc8d"
    #if IDECK_LAB_OWNED_D3D11_READBACK
    private static let httpChildHash = "0cb1758ec14e786b08339473d344daa9ac3e0030ec7c3b58eb3430284c19bf22"
    #else
    private static let httpChildHash = "c3f3ab916a8f4d11c810d3d375d0e1bf97af829f2772f06300891e52031450a4"
    #endif
    private static let httpSubmissionName = "ideck-owned-abi-submission.bin"
    private static let httpResultName = "ideck-owned-abi.bin"

    // The caller publishes the Linux submission before it receives the callback.
    // The Windows launch descriptor is held until the matching result is staged.
    static func stageOwnedHTTPSubmission(drive: URL, parent: Data, child: Data,
                                         reportID: UUID, submission: Data) throws -> PendingOwnedHTTP {
        let owned = try OwnedHTTPSubmission(submission)
        let fixture = try LabWindowsExitFixture(drive: drive, parent: parent, child: child,
                                               reportID: reportID, parentHash: httpParentHash,
                                               childHash: httpChildHash)
        try stage(owned.frame(reportID), httpSubmissionName, in: fixture.directory)
        return PendingOwnedHTTP(fixture: fixture, submission: owned)
    }

    struct PendingOwnedHTTP {
        private let fixture: LabWindowsExitFixture
        private let submission: OwnedHTTPSubmission

        fileprivate init(fixture: LabWindowsExitFixture, submission: OwnedHTTPSubmission) {
            self.fixture = fixture
            self.submission = submission
        }

        func finish(callback: Data) throws -> LabWindowsExitFixture {
            let result = try submission.windowsResult(callback, reportID: fixture.reportID)
            try LabWindowsExitFixture.stage(result, LabWindowsExitFixture.httpResultName,
                                            in: fixture.directory)
            return fixture
        }
    }
}

// Fixed localhost Steamworks diagnostic only. The Linux producer separately
// verifies the owned response body before publishing this typed completion.
fileprivate struct OwnedHTTPSubmission {
    private static let ownedContext: UInt64 = 0x696465636b6c6162
    private static let bodyLength = UInt32("iDeck-owned HTTP result\n".utf8.count)
    private static let callbackID: UInt32 = 2101
    private let call: UInt64
    private let request: UInt32
    private let context: UInt64

    init(_ bytes: Data) throws {
        guard bytes.count == 20 else { throw POSIXError(.EINVAL) }
        call = Self.read(UInt64.self, from: bytes, at: 0)
        request = Self.read(UInt32.self, from: bytes, at: 8)
        context = Self.read(UInt64.self, from: bytes, at: 12)
        guard call != 0, request != 0, context == Self.ownedContext else { throw POSIXError(.EINVAL) }
    }

    func frame(_ reportID: UUID) -> Data {
        var result = Self.envelope("IDECK-LIVE-SUB2 ", reportID: reportID)
        Self.append(call, to: &result)
        Self.append(request, to: &result)
        Self.append(context, to: &result)
        return result
    }

    func windowsResult(_ bytes: Data, reportID: UUID) throws -> Data {
        // Linux SteamAPICallCompleted (16 bytes), then HTTPRequestCompleted (24).
        guard bytes.count == 40,
              Self.read(UInt32.self, from: bytes, at: 8) == Self.callbackID,
              Self.read(UInt32.self, from: bytes, at: 12) == 24 else { throw POSIXError(.EINVAL) }
        guard Self.read(UInt64.self, from: bytes, at: 0) == call,
              Self.read(UInt32.self, from: bytes, at: 16) == request,
              Self.read(UInt64.self, from: bytes, at: 20) == context else { throw POSIXError(.ESTALE) }
        let success = Self.read(UInt8.self, from: bytes, at: 28)
        let status = Self.read(UInt32.self, from: bytes, at: 32)
        let length = Self.read(UInt32.self, from: bytes, at: 36)
        guard success == 1, status == 200, length == Self.bodyLength else { throw POSIXError(.EINVAL) }

        var result = Self.envelope("IDECK-LIVE-RES2 ", reportID: reportID)
        Self.append(call, to: &result)
        Self.append(Self.callbackID, to: &result)
        Self.append(UInt32(32), to: &result)
        Self.append(request, to: &result)
        Self.append(UInt32(0), to: &result)
        Self.append(context, to: &result)
        Self.append(UInt32(success), to: &result)
        Self.append(status, to: &result)
        Self.append(length, to: &result)
        Self.append(UInt32(0), to: &result)
        return result
    }

    private static func envelope(_ magic: String, reportID: UUID) -> Data {
        var bytes = Data(magic.utf8)
        bytes.append(contentsOf: reportID.uuidString.lowercased().utf8.filter { $0 != 45 })
        return bytes
    }

    private static func read<T: FixedWidthInteger>(_ type: T.Type, from bytes: Data, at offset: Int) -> T {
        bytes.withUnsafeBytes { T(littleEndian: $0.loadUnaligned(fromByteOffset: offset, as: type)) }
    }

    private static func append<T: FixedWidthInteger>(_ value: T, to data: inout Data) {
        var littleEndian = value.littleEndian
        withUnsafeBytes(of: &littleEndian) { data.append(contentsOf: $0) }
    }
}
