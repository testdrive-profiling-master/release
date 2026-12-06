// Common script of the dock panel pages (see DockManager.cpp)
//  C++ -> page : DockPanelState({self, title, floating, document, closable, side, tabs:[{id, title, active, closable}]})
//  page -> C++ : window.DockReady(), window.DockActivate(id), window.DockClose(id), window.DockDrag(id),
//                window.DockMoveTab(id, index), window.DockRedock(),
//                window.DockResize(edge), window.DockMaximize(),
//                window.DockFloat(id) : double click on the tab of a docked document -> floating
//                window.DockPinAll()  : double click on the empty place beside the tabs of the documents
//                                       -> all the docked edge groups : auto hide <-> docked
//                window.DockPin() : pin button (auto hide <-> docked), window.DockFlyout(id) : title on the auto hide bar
(function () {
	var self  = null;	// id of this panel
	var press = null;	// pressed tab/header : waiting for a click or a drag
	var active = null, activeTime = 0;	// active tab, and when it was selected
	var isDocument = false;
	var clickTime = 0;	// when this panel was selected by a click on its tab (the first click of a double click)
	var floatTime = 0;
	// double click on the tab of a docked document : floating window
	function floatTab(id) {
		if (!isDocument || !window.DockFloat || Date.now() - floatTime < 500) return;
		floatTime = Date.now();
		clickTime = 0;
		window.DockFloat(id);
	}

	window.DockPanelState = function (state) {
		self = state.self;
		isDocument = !!state.document && !state.floating;
		if (state.clicked) clickTime = Date.now();
		document.body.classList.toggle('dock-floating', !!state.floating);
		document.body.setAttribute('data-dock-side', state.side);
		$('#dock_float_text').text(state.title);
		$('#dock_float_icon').attr('class', state.icon || '').toggle(!!state.icon);
		$('#dock_float_busy').toggle(!!state.busy);
		$('#dock_float_close').toggle(state.closable !== false);
		$('#dock_float_maximize').html(state.maximized ? '&#xE923;' : '&#xE922;').attr('title', state.maximized ? 'Restore' : 'Maximize');
		document.body.classList.toggle('dock-maximized', !!state.maximized);
		var pinned = state.pinned !== false;
		$('#dock_pin').toggle(!!state.pinnable).toggleClass('unpinned', !pinned).attr('title', pinned ? 'Auto Hide' : 'Dock');
		document.body.classList.toggle('dock-collapsed', !!state.collapsed);
		var body = document.body.style;
		if (state.freeze && state.full && state.full[0] > 0 && state.full[1] > 0) {
			var scale = window.devicePixelRatio || 1;
			body.position = 'fixed';
			body.width    = (state.full[0] / scale) + 'px';
			body.height   = (state.full[1] / scale) + 'px';
			body.left     = (state.side === 'left') ? 'auto' : '0';
			body.right    = (state.side === 'left') ? '0' : 'auto';
			body.top      = (state.side === 'top') ? 'auto' : '0';
			body.bottom   = (state.side === 'top') ? '0' : 'auto';
		} else {
			body.position = body.width = body.height = body.left = body.right = body.top = body.bottom = '';
		}
		var $bar = $('#dock_autohide').empty();
		if (state.collapsed) (state.tabs || []).forEach(function (tab) {
			var $item = $('<div class="dock-bar-tab"></div>').attr('data-id', tab.id).attr('title', tab.title).appendTo($bar);
			if (tab.icon) $('<i class="dock-bar-icon"></i>').addClass(tab.icon).appendTo($item);
			$('<span class="dock-bar-title"></span>').text(tab.title).appendTo($item);
			if (tab.busy) $('<i class="dock-tab-busy"></i>').appendTo($item);
		});
		if (press) press.sent = -1;
		var $tabs = $('#dock_tabs').empty();
		(state.tabs || []).forEach(function (tab) {
			var $tab = $('<li class="dock-tab"></li>').toggleClass('active', !!tab.active).attr('data-id', tab.id).appendTo($tabs);
			if (tab.icon) $('<i class="dock-tab-icon"></i>').addClass(tab.icon).appendTo($tab);
			$('<span class="dock-tab-title"></span>').text(tab.title).appendTo($tab);
			if (tab.busy) $('<i class="dock-tab-busy"></i>').appendTo($tab);
			// Close button : not created after EnableWinButton(WEBGUI_BTN_CLOSE, false).
			// It is shown on the active tab only, but every closable tab keeps its place :
			// the tabs must not move when another tab is selected.
			if (tab.closable !== false)
				$('<span class="dock-tab-close" title="Close">&#xE8BB;</span>').appendTo($tab);
			if (tab.active && tab.id !== active) {
				active     = tab.id;
				activeTime = Date.now();
			}
		});
	};

	$(document).ready(function () {
		var $header = $('<div id="dock_header"><ul id="dock_tabs"></ul><span id="dock_pin" title="Auto Hide"></span></div>');
		$('body').prepend($header);
		$('#dock_pin').hide().on('click', function () { if (window.DockPin) window.DockPin(); });

		$('<div id="dock_autohide"></div>').appendTo('body').on('click', '.dock-bar-tab', function () {
			if (window.DockFlyout) window.DockFlyout($(this).attr('data-id'));
		});

		var $float = $('<div id="dock_float_bar"><div id="dock_float_title"><i id="dock_float_icon"></i><span id="dock_float_text"></span><i id="dock_float_busy" class="dock-tab-busy"></i></div><button id="dock_float_maximize" type="button" title="Maximize">&#xE922;</button><button id="dock_float_close" type="button" title="Close">&#xE8BB;</button></div>');
		var floatPress = null;
		$('body').prepend($float);
		$float.on('mousedown', function (e) {
			if (e.button === 0 && !$(e.target).closest('#dock_float_close, #dock_float_maximize').length) floatPress = {x: e.screenX, y: e.screenY};
		});
		$(document).on('mousemove', function (e) {
			if (floatPress && (Math.abs(e.screenX - floatPress.x) > 3 || Math.abs(e.screenY - floatPress.y) > 3)) {
				floatPress = null;
				window.DockDrag(self);
			}
		});
		$(document).on('mouseup', function () { floatPress = null; });
		$float.on('dblclick', function (e) {
			if (!$(e.target).closest('#dock_float_close, #dock_float_maximize').length && window.DockRedock) window.DockRedock();
		});
		$('#dock_float_close').on('click', function () { window.DockClose(self); });
		$('#dock_float_maximize').on('click', function () { if (window.DockMaximize) window.DockMaximize(); });

		['top', 'bottom', 'left', 'right', 'topleft', 'topright', 'bottomleft', 'bottomright'].forEach(function (edge) {
			$('<div class="dock-float-grip"></div>').attr('data-edge', edge).appendTo('body').on('mousedown', function (e) {
				if (e.button !== 0) return;
				e.preventDefault();
				e.stopPropagation();
				if (window.DockResize) window.DockResize(edge);
			});
		});

		$header.on('mousedown', function (e) {
			if (e.button !== 0 || $(e.target).closest('.dock-tab-close, #dock_pin').length) return;
			var $tab = $(e.target).closest('.dock-tab');
			press = {x: e.screenX, y: e.screenY, id: $tab.length ? $tab.attr('data-id') : self, tab: $tab.length > 0, dragged: false, sent: -1};
		});
		$(document).on('mousemove', function (e) {
			if (!press) return;
			if (!press.dragged && Math.abs(e.screenX - press.x) <= 4 && Math.abs(e.screenY - press.y) <= 4) return;
			press.dragged = true;
			var rect = $header[0].getBoundingClientRect();
			if (press.tab && e.clientY >= rect.top - 12 && e.clientY <= rect.bottom + 12 && e.clientX >= rect.left - 12 && e.clientX <= rect.right + 12) {
				var current = -1, target = 0;
				$('#dock_tabs .dock-tab').each(function (index) {
					if ($(this).attr('data-id') === press.id) {
						current = index;
					} else {
						var r = this.getBoundingClientRect();
						if ((r.left + r.right) / 2 < e.clientX) target++;
					}
				});
				if (current >= 0 && target !== current && target !== press.sent) {
					press.sent = target;
					window.DockMoveTab(press.id, target);
				}
				return;
			}
			var id = press.id;
			press = null;
			window.DockDrag(id);
		});
		$(document).on('mouseup', function () {
			if (press && press.tab && !press.dragged && press.id !== self) window.DockActivate(press.id);
			else if (press && press.tab && !press.dragged && Date.now() - clickTime < 500) floatTab(self);
			press = null;
		});
		$header.on('dblclick', function (e) {
			if (isDocument && !$(e.target).closest('.dock-tab, #dock_pin').length && window.DockPinAll) window.DockPinAll();
		});
		$header.on('dblclick', '.dock-tab', function (e) {
			if (!$(e.target).closest('.dock-tab-close').length) floatTab($(this).attr('data-id'));
		});
		$header.on('click', '.dock-tab.active .dock-tab-close', function () {
			if (Date.now() - activeTime > 500) window.DockClose(self);
		});
		$(document).on('contextmenu dragstart', function (e) { e.preventDefault(); });

		if (window.DockReady) window.DockReady();
	});
})();

// Sizes in screen pixels, for the drawings which must be sharp at a display scale like 125% (tree lines, [+] boxes).
// With such a scale, a css pixel is not a whole screen pixel : a 1px line or a 9px box would be blurred, or drawn
// differently from place to place. So their sizes and positions are given as whole numbers of screen pixels :
//   --dp          : 1 screen pixel
//   --box         : size of a [+] / [-] box (about 9px, an odd number of screen pixels), --box-mid : its middle line
//   --row         : height of a tree row (about 17px),  --row-mid : middle of the row
//   --toggle      : width of the place of the box (about 14px), --box-x / --box-y : place of the box in it
//   --line-x      : horizontal position of the vertical tree line (center of the box)
//   --indent      : indent of the children (about 13px)
//   --prow        : height of a property row (about 19px), --pbox-y : place of the box in the group header
(function () {
	function update() {
		var scale = window.devicePixelRatio || 1;
		var px    = function (n) { return (n / scale) + 'px'; };
		var whole = function (css) { return Math.round(css * scale); };
		var box = whole(9);
		if (box % 2 === 0) box += 1;
		var row = whole(17), toggle = whole(14), prow = whole(19);
		var boxX = Math.round((toggle - box) / 2), boxY = Math.round((row - box) / 2);
		var style = document.documentElement.style;
		style.setProperty('--dp', px(1));
		style.setProperty('--box', px(box));
		style.setProperty('--box-mid', px((box - 3) / 2));
		style.setProperty('--row', px(row));
		style.setProperty('--row-mid', px(boxY + (box - 1) / 2));
		style.setProperty('--toggle', px(toggle));
		style.setProperty('--box-x', px(boxX));
		style.setProperty('--box-y', px(boxY));
		style.setProperty('--line-x', px(boxX + (box - 1) / 2));
		style.setProperty('--indent', px(whole(13)));
		style.setProperty('--prow', px(prow));
		style.setProperty('--pbox-y', px(Math.round((prow - box) / 2)));
		var list = document.querySelectorAll('.dock-pixel-origin');
		for (var i = 0; i < list.length; i++) {
			var el = list[i];
			el.style.marginLeft = el.style.marginTop = '0px';
			var rect = el.getBoundingClientRect();
			el.style.marginLeft = ((Math.ceil(rect.left * scale - 0.01) - rect.left * scale) / scale) + 'px';
			el.style.marginTop  = ((Math.ceil(rect.top * scale - 0.01) - rect.top * scale) / scale) + 'px';
		}
	}
	window.DockUpdatePixels = update;
	update();
	window.addEventListener('resize', update);
	document.addEventListener('DOMContentLoaded', update);
	window.addEventListener('load', update);
})();

// Keys of the web browser which must not work in this program :
// Ctrl + mouse wheel (zoom), F3 (find), F7 (caret browsing)
window.addEventListener('wheel', function (e) {
	if (e.ctrlKey) e.preventDefault();
}, {passive: false, capture: true});
window.addEventListener('keydown', function (e) {
	if (e.key === 'F3' || e.key === 'F7' || e.keyCode === 114 || e.keyCode === 118) e.preventDefault();
}, true);

// Shortcut keys of the program : sent to C++ (DockManager::SetShortcutHandler) from any page which has the focus.
//   Shift+Esc   : 'Clean up' of the menu bar
//   Ctrl+B      : 'Rebuild All' of the menu bar
window.addEventListener('keydown', function (e) {
	var key = '';
	if (e.key === 'Escape' && e.shiftKey && !e.ctrlKey && !e.altKey) key = 'Shift+Escape';
	else if ((e.key === 'b' || e.key === 'B' || e.code === 'KeyB') && e.ctrlKey && !e.shiftKey && !e.altKey) key = 'Ctrl+B';
	if (!key) return;
	e.preventDefault();
	e.stopPropagation();
	if (!e.repeat && window.DockShortcut) window.DockShortcut(key);
}, true);

// Called from C++ when the window of this page is shown for the first time : it is transparent until this page
// answers (window.DockPainted), after the page is really drawn. (two frames, and a little time for them to be shown)
function DockPaintNotify() {
	requestAnimationFrame(function () {
		requestAnimationFrame(function () {
			setTimeout(function () { if (window.DockPainted) window.DockPainted(); }, 30);
		});
	});
}
