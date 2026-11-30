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

    init(drive: URL, parent: Data, child: Data, reportID: UUID = UUID()) throws {
        let drive = drive.standardizedFileURL
        guard drive.isFileURL, drive.resolvingSymlinksInPath().path == drive.path,
              Self.matchesHash(parent, Self.parentHash), Self.matchesHash(child, Self.childHash) else {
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
