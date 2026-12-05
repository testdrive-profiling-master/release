// Docking window support for the frame of the main window (see DockManager.cpp)
//  C++ -> page : DockSetInsets(), SetStatus(), SetStopButton(), SetProgress(), FrameSetCaption(), FrameSetTooltips(), FrameSetBackgroundText()
//  page -> C++ : window.DockInit(origin), window.DockShowMenu(x, y), window.DockSetMargin(left, top, right, bottom),
//                window.DockCaption(command)

// reserve the area covered by the docked tool panels (arguments are in device pixels)
function DockSetInsets(left, top, right, bottom) {
	var scale = window.devicePixelRatio || 1;
	var style = document.documentElement.style;
	style.paddingLeft   = (left / scale) + 'px';
	style.paddingTop    = (top / scale) + 'px';
	style.paddingRight  = (right / scale) + 'px';
	style.paddingBottom = (bottom / scale) + 'px';
	BackgroundLayout();
}

$(document).ready(function () {
	if (window.DockInit) window.DockInit(location.origin);
	FrameUpdateMargin();
	window.addEventListener('resize', FrameUpdateMargin);
	// 'Stop' button of the status bar : the program is ended by C++
	$('#status_stop').on('click', function () {
		if (window.StatusStop) window.StatusStop();
	});
	// mail address of the status bar : opened by C++ (the page itself must not navigate to it)
	$('#status_mail').on('click', function (e) {
		if (window.StatusMail) {
			e.preventDefault();
			window.StatusMail();
		}
	});

	TitleBarInit();

	$('#background_image').on('load', BackgroundLayout);
	window.addEventListener('resize', BackgroundLayout);
	BackgroundLoad();
	BackgroundLayout();

	$('#menu_language').on('click', function () {
		var scale = window.devicePixelRatio || 1;
		var rect  = this.getBoundingClientRect();
		if (window.MenuLanguage) window.MenuLanguage(Math.round(rect.left * scale), Math.round(rect.bottom * scale));
	});
	$('#menu_build').on('click', function () {
		var scale = window.devicePixelRatio || 1;
		var rect  = this.getBoundingClientRect();
		if (window.MenuBuild) window.MenuBuild(Math.round(rect.left * scale), Math.round(rect.bottom * scale));
	});
	$('#menu_project').on('click', function () {
		var scale = window.devicePixelRatio || 1;
		var rect  = this.getBoundingClientRect();
		if (window.MenuProject) window.MenuProject(Math.round(rect.left * scale), Math.round(rect.bottom * scale));
	});
	$('#menu_info').on('click', function () { if (window.MenuInfo) window.MenuInfo(); });
	$('#menu_homepage').on('click', function () { if (window.MenuHomepage) window.MenuHomepage(); });
	// light / dark theme : C++ changes it for every window (ApplyTheme of theme.js). The icon is the theme to change to.
	function ThemeIcon() { $('#menu_theme i').attr('class', (window.Theme === 'dark') ? 'fa-solid fa-sun' : 'fa-solid fa-moon'); }
	$('#menu_theme').on('click', function () { if (window.MenuTheme) window.MenuTheme(); });
	window.addEventListener('themechange', ThemeIcon);
	ThemeIcon();
	$('#menu_view').on('click', function () {
		var scale = window.devicePixelRatio || 1;
		var rect  = this.getBoundingClientRect();
		window.DockShowMenu(Math.round(rect.left * scale), Math.round(rect.bottom * scale));
	});
});

//----------------------------------------------------------------- menu bar & status bar
// Both are fixed to the main window, the docking windows stay between them.
// (the gap between the docking windows and the status bar is added by DockManager : same as the gap between the docked windows)

var FRAME_GAP = 2;	// gap (px) at the left and right edge of the main window
function FrameUpdateMargin() {
	if (!window.DockSetMargin) return;
	var scale  = window.devicePixelRatio || 1;
	var menu   = document.getElementById('menu_bar');
	var status = document.getElementById('status_bar');
	var top    = menu ? Math.round(menu.getBoundingClientRect().bottom * scale) : 0;
	// gap of FRAME_GAP at the left and right edge of the main window (index.css : #status_bar { left, right })
	var side   = Math.round(FRAME_GAP * scale);
	var bottom = status ? Math.round((window.innerHeight - status.getBoundingClientRect().top) * scale) : 0;
	if (FrameUpdateMargin.top !== top || FrameUpdateMargin.bottom !== bottom || FrameUpdateMargin.side !== side) {
		FrameUpdateMargin.top    = top;
		FrameUpdateMargin.bottom = bottom;
		FrameUpdateMargin.side   = side;
		window.DockSetMargin(side, top, side, bottom);
	}
}

// Background image : at the center of the area, within BACKGROUND_RATIO (25%) of its width and height.
// Its size is a whole number of screen pixels.
// (with a display scale like 125%, a css pixel is not a screen pixel : the image would be blurred)
//  - vector image (.svg) : scaled up or down to the size, and drawn sharp at any size.
//    The file needs 'width', 'height' and 'viewBox'.
//  - bitmap image : scaled down only, never enlarged.
var BACKGROUND_RATIO      = 0.25;
var BackgroundVector      = false;		// the image is a vector image (.svg)

// A vector image (.svg) is read as a text, and given to the image as an 'image/svg+xml' object :
// it is shown whatever content type the server of the pages answers for a '.svg' file (an <img> shows nothing
// unless the type is 'image/svg+xml').
function BackgroundLoad() {
	var img = document.getElementById('background_image');
	var src = img ? img.getAttribute('src') : null;
	if (!src || !/\.svg([?#].*)?$/i.test(src)) return;
	BackgroundVector = true;
	if (!window.fetch || !window.Blob || !window.URL) return;
	fetch(src).then(function (response) {
		if (!response.ok) throw new Error(response.status);
		return response.text();
	}).then(function (text) {
		img.src = URL.createObjectURL(new Blob([text], { type: 'image/svg+xml' }));
	}).catch(function () {});	// not read : the image stays as the page gave it
}

function BackgroundLayout() {
	var img = document.getElementById('background_image');
	if (!img || !img.naturalWidth || !img.naturalHeight) return;
	var scale = window.devicePixelRatio || 1;
	var area  = document.body.getBoundingClientRect();
	var nw = img.naturalWidth, nh = img.naturalHeight;
	var fit = Math.min(area.width * scale * BACKGROUND_RATIO / nw, area.height * scale * BACKGROUND_RATIO / nh);
	if (!BackgroundVector) fit = Math.min(fit, 1);
	var w = Math.max(1, Math.floor(nw * fit)), h = Math.max(1, Math.floor(nh * fit));	// in screen pixels
	img.style.width  = (w / scale) + 'px';
	img.style.height = (h / scale) + 'px';
	var left = Math.round((area.left + (area.width - w / scale) / 2) * scale) / scale;
	var top  = Math.round((area.top + (area.height - h / scale) / 2) * scale) / scale;
	img.style.left = (left - area.left) + 'px';
	img.style.top  = (top - area.top) + 'px';
	BackgroundDraw();	// (the image is seen by its canvas)
}

// Ripples of the background : the mouse makes waves on the background image like on the water,
// and the image is seen refracted (bent) by them. Only the area of the image : the mouse makes waves only on it.
//  - a small height map of the water (one cell for RIPPLE_CELL x RIPPLE_CELL screen pixels) is calculated each frame,
//    and each pixel of the image is taken from the place which the slope of the water points to.
// To cost nothing while it is not seen :
//  - only while no document is docked to the center (C++ tells it : FrameSetDocumentDocked)
//  - it runs only while the water moves : when the waves are gone, the plain image is drawn again and the buffers
//    are released. No timer and no frame runs until the mouse moves on the image again.
// The values below are for an image of RIPPLE_BASE screen pixels height. For another size, the lengths (the cell,
// the distance of the mouse, the shift of the image) grow or shrink with the image : the waves and the refraction
// look the same relative to the picture, at any size of it. (the number of the cells stays about the same, too)
var RIPPLE_BASE     = 100;	// height of the image (screen pixels) which the values are for
var RIPPLE_CELL     = 2;	// size of a cell of the water (screen pixels)
var RIPPLE_DROP     = 14;	// height of the wave which the mouse makes
var RIPPLE_STEP     = 6;	// distance of the mouse between two waves (screen pixels)
var RIPPLE_DAMPING  = 1 / 32;	// loss of the height in a frame
var RIPPLE_REFRACT  = 1.2;	// shift of the image (screen pixels) by a slope of 1
var RIPPLE_SHIFT    = 12;	// limit of the shift (screen pixels)
var RippleEnable    = true;	// no document is docked
var Ripple          = null;	// state while the water moves (null : not running)

// Draw the image to the canvas, which is put exactly on the place of the image : called by BackgroundLayout.
// Only the canvas is seen (the <img> itself is hidden, index.css) : the plain image while the water is calm,
// the refracted one while it moves. So nothing changes on the screen when the ripples start or stop.
function BackgroundDraw() {
	var img = document.getElementById('background_image'), canvas = document.getElementById('background_ripple');
	RippleStop();
	if (!img || !canvas || !img.naturalWidth || !img.naturalHeight) return;
	// size in screen pixels : exactly the size which BackgroundLayout gave to the image
	var scale = window.devicePixelRatio || 1;
	var w = Math.round(parseFloat(img.style.width) * scale), h = Math.round(parseFloat(img.style.height) * scale);
	if (!(w > 0) || !(h > 0)) return;
	canvas.width  = w;		// (the canvas is cleared)
	canvas.height = h;
	canvas.style.left   = img.style.left;
	canvas.style.top    = img.style.top;
	canvas.style.width  = img.style.width;
	canvas.style.height = img.style.height;
	canvas.getContext('2d').drawImage(img, 0, 0, w, h);
}

// stop : the plain image is drawn again, and the buffers are released
function RippleStop() {
	if (!Ripple) return;
	if (Ripple.frame) cancelAnimationFrame(Ripple.frame);
	Ripple.ctx.putImageData(Ripple.source, 0, 0);
	Ripple = null;
}

// start : the plain image is read from the canvas
function RippleStart() {
	var canvas = document.getElementById('background_ripple');
	if (!canvas) return false;
	var w = canvas.width, h = canvas.height;	// in screen pixels
	if (w < 8 || h < 8) return false;
	var ctx = canvas.getContext('2d'), source;
	try {
		source = ctx.getImageData(0, 0, w, h);
	} catch (e) {
		RippleEnable = false;	// the pixels of the image can't be read : no effect
		return false;
	}
	var image = ctx.createImageData(w, h);
	var ratio = h / RIPPLE_BASE;						// size of the image, relative to the size which the values are for
	var cell  = Math.max(1, RIPPLE_CELL * ratio);		// (not smaller than a screen pixel)
	var sw = Math.ceil(w / cell) + 2, sh = Math.ceil(h / cell) + 2;	// (a border of one cell)
	Ripple = {
		w: w, h: h, sw: sw, sh: sh, scale: w / (canvas.clientWidth || w),
		cell: cell, step: RIPPLE_STEP * ratio, refract: RIPPLE_REFRACT * ratio, shift: Math.max(1, RIPPLE_SHIFT * ratio),
		now: new Float32Array(sw * sh), old: new Float32Array(sw * sh),	// height of the water : this frame, the last frame
		src: new Uint32Array(source.data.buffer), dst: new Uint32Array(image.data.buffer),
		source: source, image: image, ctx: ctx, frame: 0, input: 0, last: null
	};
	return true;
}

// a wave at (x, y) of the image, in screen pixels
function RippleDrop(x, y) {
	var r = Ripple, cx = Math.floor(x / r.cell) + 1, cy = Math.floor(y / r.cell) + 1;
	for (var dy = -3; dy <= 3; dy++) {
		for (var dx = -3; dx <= 3; dx++) {
			var px = cx + dx, py = cy + dy, d = dx * dx + dy * dy;
			if (d > 9 || px < 1 || py < 1 || px >= r.sw - 1 || py >= r.sh - 1) continue;
			r.now[py * r.sw + px] -= RIPPLE_DROP * (1 - d / 10);
		}
	}
}

function RippleFrame() {
	var r = Ripple;
	if (!r) return;
	r.frame = 0;
	var sw = r.sw, sh = r.sh, a = r.now, b = r.old, x, y, i, v, top = 0;
	// the water moves : each cell follows its 4 neighbors, and loses a little height
	for (y = 1; y < sh - 1; y++) {
		for (x = 1, i = y * sw + 1; x < sw - 1; x++, i++) {
			v  = (a[i - 1] + a[i + 1] + a[i - sw] + a[i + sw]) * 0.5 - b[i];
			v -= v * RIPPLE_DAMPING;
			b[i] = v;
			if (v > top) top = v; else if (-v > top) top = -v;
		}
	}
	r.now = b;
	r.old = a;
	if (top < 0.35 && performance.now() - r.input > 300) { RippleStop(); return; }	// the water is calm again
	// the image through the water : each pixel is taken from the place which the slope points to
	var w = r.w, h = r.h, src = r.src, dst = r.dst, p = 0, sx, sy, row;
	var cell = r.cell, refract = r.refract, shift = r.shift;	// (by the size of the image)
	for (y = 0; y < h; y++) {
		row = (((y / cell) | 0) + 1) * sw + 1;
		for (x = 0; x < w; x++, p++) {
			i  = row + ((x / cell) | 0);
			sx = (b[i - 1] - b[i + 1]) * refract;
			sy = (b[i - sw] - b[i + sw]) * refract;
			if (sx > -0.5 && sx < 0.5 && sy > -0.5 && sy < 0.5) { dst[p] = src[p]; continue; }
			sx = x + ((sx > shift ? shift : sx < -shift ? -shift : sx) | 0);
			sy = y + ((sy > shift ? shift : sy < -shift ? -shift : sy) | 0);
			if (sx < 0) sx = 0; else if (sx >= w) sx = w - 1;
			if (sy < 0) sy = 0; else if (sy >= h) sy = h - 1;
			dst[p] = src[sy * w + sx];
		}
	}
	r.ctx.putImageData(r.image, 0, 0);
	r.frame = requestAnimationFrame(RippleFrame);
}

function RippleMove(e) {
	if (!RippleEnable) return;
	var canvas = document.getElementById('background_ripple');
	if (!canvas) return;
	var rect = canvas.getBoundingClientRect();
	var x = e.clientX - rect.left, y = e.clientY - rect.top;
	if (x < 0 || y < 0 || x >= rect.width || y >= rect.height) {	// out of the image
		if (Ripple) Ripple.last = null;
		return;
	}
	if (!Ripple && !RippleStart()) return;
	var r = Ripple;
	x *= r.scale;
	y *= r.scale;
	if (r.last && Math.abs(x - r.last.x) < r.step && Math.abs(y - r.last.y) < r.step) return;
	r.last  = {x: x, y: y};
	r.input = performance.now();
	RippleDrop(x, y);
	if (!r.frame) r.frame = requestAnimationFrame(RippleFrame);
}

// called from C++ (DockManager::Layout) : a document is docked to the center (the background is not seen), or not
function FrameSetDocumentDocked(docked) {
	RippleEnable = !docked;
	if (docked) RippleStop();
}

// (not for a user who turned off the animations of Windows)
if (!(window.matchMedia && window.matchMedia('(prefers-reduced-motion: reduce)').matches))
	document.addEventListener('mousemove', RippleMove, {passive: true});

// called from C++ (DockManager::SetBackgroundText) : small text at the right bottom of the background
// (the suffix of an ordinal number is shown as a subscript : 1st, 2nd, 3rd, 4th)
function FrameSetBackgroundText(text) {
	var html = $('<div>').text(text || '').html();	// (escaped)
	$('#background_text').html(html.replace(/(\d)(st|nd|rd|th)\b/g, '$1<sub>$2</sub>'));
}

// called from C++ : balloon tip which points at a menu bar button (DockManager::ShowBalloon)
// (a little later : the button may be shown just now, and the main window too)
function MenuBalloon(id, text) {
	setTimeout(function () {
		var button = document.getElementById(id);
		if (!button || !button.getClientRects().length || button.disabled || !window.DockBalloon) return;	// (not while the button is hidden or disabled)
		var scale = window.devicePixelRatio || 1;
		var rect  = button.getBoundingClientRect();
		window.DockBalloon(Math.round((rect.left + rect.width / 2) * scale), Math.round((rect.bottom - 4) * scale), text);
	}, 500);
}

// called from C++ : show or hide a menu bar button
function MenuShow(id, show) {
	$('#' + id).css('display', show ? '' : 'none');
}

// called from C++ : enable or disable a menu bar button
function MenuEnable(id, enable) {
	$('#' + id).prop('disabled', !enable);
}

// called from C++ : change the text of a menu bar button (its icons are kept), e.g. by the language
function MenuSetText(id, text) {
	var $button = $('#' + id);
	if (!$button.length) return;
	$button.contents().filter(function () { return this.nodeType === 3; }).remove();
	var $icon = $button.children('i').first();
	if ($icon.length) $icon.after(document.createTextNode(' ' + text + ' '));
	else $button.prepend(document.createTextNode(text + ' '));
}

// called from C++ : progress bar at the center of the status bar
//   SetProgress(percent)       : show the bar, 0 ~ 100. The text beside it is 'N%'.
//   SetProgress(percent, text) : with a text in place of 'N%'
//   SetProgress(-1)            : hide (also null / no argument)
function SetProgress(percent, text) {
	var $progress = $('#status_progress');
	if (percent === undefined || percent === null || isNaN(percent) || percent < 0) {
		$progress.removeClass('active');
		$('#status_progress_bar').css('width', '0');	// the next one starts from 0
		return;
	}
	percent = Math.min(100, Math.max(0, Number(percent)));
	$('#status_progress_bar').css('width', percent + '%');
	$('#status_progress_text').text((text === undefined || text === null || text === '') ? (Math.round(percent) + '%') : text);
	$progress.addClass('active');
}

// called from C++ : 'Stop' button at the right of the status bar, shown while a program runs long
function SetStopButton(show, text) {
	if (text) $('#status_stop_text').text(text);
	$('#status_stop').toggleClass('active', !!show);
}

// called from C++ : message on the left side of the status bar
function SetStatus(text) {
	$('#status_text').text(text);
}

//----------------------------------------------------------------- title bar
// The main window has no native title bar : #title_bar draws it and sends the commands to C++.
//   window.DockCaption('move' | 'resize_top' | 'resize_topleft' | 'resize_topright' | 'minimize' | 'maximize' | 'close')
//   window.DockCaption('sysmenu', x, y) : system menu at the client position (device pixels)

// tooltips of the window buttons (changed by the language : FrameSetTooltips)
var TitleTooltips = { minimize: 'Minimize', maximize: 'Maximize', restore: 'Restore', close: 'Close' };

function TitleTooltipsApply() {
	$('#title_minimize').attr('title', TitleTooltips.minimize);
	$('#title_maximize').attr('title', $('#title_bar').hasClass('maximized') ? TitleTooltips.restore : TitleTooltips.maximize);
	$('#title_close').attr('title', TitleTooltips.close);
}

// called from C++ : {minimize, maximize, restore, close}
function FrameSetTooltips(tooltips) {
	$.extend(TitleTooltips, tooltips);
	TitleTooltipsApply();
}

// called from C++ : {title, text, logo, active, maximized, busy}
function FrameSetCaption(state) {
	$('#title_text').text(state.title);
	// center : logo image + text (DockManager::SetCaptionText)
	var $center = $('#title_center');
	if (!$center.children().length) {
		$center.empty().append('<img id="title_logo" alt="">').append('<span id="title_caption"></span>');
		$('#title_logo').hide().on('error', function () { $(this).hide(); }).on('load', function () { $(this).show(); });
	}
	$('#title_caption').text(state.text);
	var logo = state.logo || '';
	if ($('#title_logo').attr('data-src') !== logo) {
		$('#title_logo').attr('data-src', logo).hide();
		if (logo) $('#title_logo').attr('src', logo); else $('#title_logo').removeAttr('src');
	}
	$('#title_bar').toggleClass('inactive', !state.active).toggleClass('maximized', !!state.maximized);
	$('#title_bar').toggleClass('busy', !!state.busy);
	$('#title_close').prop('disabled', !!state.busy);
	$('#title_maximize').html(state.maximized ? '&#xE923;' : '&#xE922;');
	TitleTooltipsApply();
	document.title = state.title;
}

function TitleBarInit() {
	var $bar  = $('#title_bar');
	var press = null;
	if (!$bar.length || !window.DockCaption) return;

	$('#title_minimize').on('click', function () { window.DockCaption('minimize'); });
	$('#title_maximize').on('click', function () { window.DockCaption('maximize'); });
	$('#title_close').on('click', function () { window.DockCaption('close'); });

	function SystemMenu(x, y) {
		var scale = window.devicePixelRatio || 1;
		window.DockCaption('sysmenu', Math.round(x * scale), Math.round(y * scale));
	}
	$('#title_icon').on('click', function () {
		var rect = $bar[0].getBoundingClientRect();
		SystemMenu(rect.left, rect.bottom);
	});
	$('#title_icon').on('dblclick', function () { window.DockCaption('close'); });
	$bar.on('contextmenu', function (e) {
		e.preventDefault();
		if (!$(e.target).closest('#title_buttons').length) SystemMenu(e.clientX, e.clientY);
	});

	$bar.on('mousedown', function (e) {
		if (e.button !== 0) return;
		if ($(e.target).is('#title_resize')) {
			var corner = 10;
			window.DockCaption((e.clientX < corner) ? 'resize_topleft' : (e.clientX >= window.innerWidth - corner) ? 'resize_topright' : 'resize_top');
			e.preventDefault();
			return;
		}
		if ($(e.target).closest('#title_buttons, #title_icon').length) return;
		press = {x: e.screenX, y: e.screenY, command: 'move'};
	});
	$(document).on('mousemove', function (e) {
		if (press && (Math.abs(e.screenX - press.x) > 3 || Math.abs(e.screenY - press.y) > 3)) {
			var command = press.command;
			press = null;
			window.DockCaption(command);
		}
	});
	$(document).on('mouseup', function () { press = null; });
	$bar.on('dblclick', function (e) {
		if (!$(e.target).closest('#title_buttons, #title_icon').length) window.DockCaption('maximize');
	});
}

// (zoom, find, context menu of the web browser, and the shortcut keys of the program : the script of DockManager, __sPageScript)

// Called from C++ when the window of this page is shown for the first time : it is transparent until this page
// answers (window.DockPainted), after the page is really drawn. (two frames, and a little time for them to be shown)
function DockPaintNotify() {
	requestAnimationFrame(function () {
		requestAnimationFrame(function () {
			setTimeout(function () { if (window.DockPainted) window.DockPainted(); }, 30);
		});
	});
}
