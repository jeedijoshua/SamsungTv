import AVFoundation
import CoreGraphics
import ImageIO
import Foundation
import UniformTypeIdentifiers

let path = CommandLine.arguments[1]
let destination = CommandLine.arguments[2]
let asset = AVURLAsset(url: URL(fileURLWithPath: path))
let duration = CMTimeGetSeconds(asset.duration)
let track = asset.tracks(withMediaType: .video).first!
print("duration=\(duration) size=\(track.naturalSize) nominalFPS=\(track.nominalFrameRate) audioTracks=\(asset.tracks(withMediaType: .audio).count)")
let generator = AVAssetImageGenerator(asset: asset)
generator.appliesPreferredTrackTransform = true
generator.requestedTimeToleranceBefore = .zero
generator.requestedTimeToleranceAfter = .zero
let count = Int(duration * 30)
func sample(_ image: CGImage) -> (Double, [UInt8]) {
    let width = 64, height = 36
    var bytes = [UInt8](repeating: 0, count: width * height * 4)
    bytes.withUnsafeMutableBytes { raw in
        let context = CGContext(data: raw.baseAddress, width: width, height: height, bitsPerComponent: 8,
                                bytesPerRow: width * 4, space: CGColorSpaceCreateDeviceRGB(),
                                bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
        context.draw(image, in: CGRect(x: 0, y: 0, width: width, height: height))
    }
    var sum = 0.0
    for i in stride(from: 0, to: bytes.count, by: 4) { sum += Double(bytes[i]) + Double(bytes[i+1]) + Double(bytes[i+2]) }
    return (sum / Double(width * height * 3), bytes)
}
func save(_ image: CGImage, _ name: String) {
    let url = URL(fileURLWithPath: destination).appendingPathComponent(name)
    let output = CGImageDestinationCreateWithURL(url as CFURL, UTType.png.identifier as CFString, 1, nil)!
    CGImageDestinationAddImage(output, image, nil)
    _ = CGImageDestinationFinalize(output)
}
try FileManager.default.createDirectory(atPath: destination, withIntermediateDirectories: true)
var first: [UInt8] = []
var previous: [UInt8] = []
var last: [UInt8] = []
var brightness: [Double] = []
var maxAdjacent = (0, 0.0)
for index in 0..<count {
    let time = CMTime(seconds: Double(index) / 30, preferredTimescale: 600)
    let image: CGImage
    do { image = try generator.copyCGImage(at: time, actualTime: nil) }
    catch { if index < 2 { print("decodeError index=\(index) \(error)") }; continue }
    let (luma, pixels) = sample(image)
    if index == 0 { first = pixels; save(image, "first.png") }
    if index == count / 2 { save(image, "middle.png") }
    if index == count - 1 { save(image, "last.png") }
    brightness.append(luma)
    if !previous.isEmpty {
        let difference = zip(previous, pixels).map { abs(Int($0) - Int($1)) }.reduce(0,+)
        let mean = Double(difference) / Double(pixels.count)
        if mean > maxAdjacent.1 { maxAdjacent = (index, mean) }
    }
    previous = pixels
    last = pixels
}
let boundary = Double(zip(first, last).map { abs(Int($0) - Int($1)) }.reduce(0,+)) / Double(max(1, first.count))
print("frames=\(brightness.count) minLuma=\(brightness.min() ?? 0) maxLuma=\(brightness.max() ?? 0) boundaryMAD=\(boundary) maxAdjacentFrame=\(maxAdjacent.0) maxAdjacentMAD=\(maxAdjacent.1)")
print("firstLuma=\(brightness.first ?? 0) lastLuma=\(brightness.last ?? 0)")
if brightness.isEmpty { exit(2) }
