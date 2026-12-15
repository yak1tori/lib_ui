// This file is part of Desktop App Toolkit,
// a set of libraries for developing nice desktop applications.
//
// For license and copyright information please follow this link:
// https://github.com/desktop-app/legal/blob/master/LEGAL
//
#pragma once

#include <QtGui/QImage>
#include <QtGui/QPixmap>

namespace Ui {

// Radius is measured in pixels of the passed image.
[[nodiscard]] QImage BlurImage(const QImage &image, int radius);
[[nodiscard]] QPixmap BlurPixmap(const QPixmap &pixmap, int radius);

} // namespace Ui
