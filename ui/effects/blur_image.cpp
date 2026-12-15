// This file is part of Desktop App Toolkit,
// a set of libraries for developing nice desktop applications.
//
// For license and copyright information please follow this link:
// https://github.com/desktop-app/legal/blob/master/LEGAL
//
#include "ui/effects/blur_image.h"

#include <algorithm>
#include <vector>

namespace Ui {
namespace {

constexpr auto kDownscale = 4;
constexpr auto kPasses = 2;

void BlurLine(const QRgb *source, QRgb *target, int size, int radius, int *sums) {
	sums[0] = sums[1] = sums[2] = sums[3] = 0;
	for (auto i = 0; i != size; ++i) {
		const auto color = source[i];
		sums[4 * i + 4] = sums[4 * i] + qRed(color);
		sums[4 * i + 5] = sums[4 * i + 1] + qGreen(color);
		sums[4 * i + 6] = sums[4 * i + 2] + qBlue(color);
		sums[4 * i + 7] = sums[4 * i + 3] + qAlpha(color);
	}
	for (auto i = 0; i != size; ++i) {
		const auto from = std::max(0, i - radius);
		const auto till = std::min(size - 1, i + radius);
		const auto count = till - from + 1;
		target[i] = qRgba(
			(sums[4 * till + 4] - sums[4 * from]) / count,
			(sums[4 * till + 5] - sums[4 * from + 1]) / count,
			(sums[4 * till + 6] - sums[4 * from + 2]) / count,
			(sums[4 * till + 7] - sums[4 * from + 3]) / count);
	}
}

void BlurHorizontal(QImage &image, int radius) {
	const auto width = image.width();
	const auto height = image.height();
	if (width < 2) {
		return;
	}
	auto source = std::vector<QRgb>(width);
	auto target = std::vector<QRgb>(width);
	auto sums = std::vector<int>(4 * (width + 1));
	for (auto y = 0; y != height; ++y) {
		const auto line = reinterpret_cast<QRgb*>(image.scanLine(y));
		std::copy(line, line + width, source.begin());
		BlurLine(source.data(), target.data(), width, radius, sums.data());
		std::copy(target.begin(), target.end(), line);
	}
}

void BlurVertical(QImage &image, int radius) {
	const auto width = image.width();
	const auto height = image.height();
	if (height < 2) {
		return;
	}
	auto source = std::vector<QRgb>(height);
	auto target = std::vector<QRgb>(height);
	auto sums = std::vector<int>(4 * (height + 1));
	for (auto x = 0; x != width; ++x) {
		for (auto y = 0; y != height; ++y) {
			source[y] = reinterpret_cast<QRgb*>(image.scanLine(y))[x];
		}
		BlurLine(source.data(), target.data(), height, radius, sums.data());
		for (auto y = 0; y != height; ++y) {
			reinterpret_cast<QRgb*>(image.scanLine(y))[x] = target[y];
		}
	}
}

} // namespace

QImage BlurImage(const QImage &image, int radius) {
	if (image.isNull() || radius <= 0) {
		return image;
	}
	auto small = image.convertToFormat(QImage::Format_ARGB32_Premultiplied)
		.scaled(
			std::max(1, image.width() / kDownscale),
			std::max(1, image.height() / kDownscale),
			Qt::IgnoreAspectRatio,
			Qt::SmoothTransformation);
	const auto smallRadius = std::max(1, radius / kDownscale);
	for (auto pass = 0; pass != kPasses; ++pass) {
		BlurHorizontal(small, smallRadius);
		BlurVertical(small, smallRadius);
	}
	auto result = small.scaled(
		image.size(),
		Qt::IgnoreAspectRatio,
		Qt::SmoothTransformation);
	result.setDevicePixelRatio(1.);
	return result;
}

QPixmap BlurPixmap(const QPixmap &pixmap, int radius) {
	if (pixmap.isNull()) {
		return QPixmap();
	}
	const auto ratio = pixmap.devicePixelRatio();
	auto result = QPixmap::fromImage(BlurImage(pixmap.toImage(), radius));
	result.setDevicePixelRatio(ratio);
	return result;
}

} // namespace Ui
