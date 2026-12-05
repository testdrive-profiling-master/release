// Theme of a page : 'light' (default) or 'dark'. Linked by every page, right after theme.css.
//   ApplyTheme(theme) : called from C++ (DockManager::SetTheme). The page gets the event 'themechange'.
(function () {
	var KEY = 'testdrive_theme';
	window.Theme = 'light';
	window.ApplyTheme = function (theme) {
		theme = (theme === 'dark') ? 'dark' : 'light';
		var changed = (theme !== window.Theme);
		window.Theme = theme;
		document.documentElement.setAttribute('data-theme', theme);
		document.documentElement.setAttribute('data-bs-theme', theme);	// Bootstrap
		try { localStorage.setItem(KEY, theme); } catch (e) {}
		if (changed) window.dispatchEvent(new Event('themechange'));
	};
	// the theme of the last time, before the page is drawn (C++ gives the right one when the page is loaded)
	var saved = null;
	try { saved = localStorage.getItem(KEY); } catch (e) {}
	window.ApplyTheme(saved);
	// changed in another window of the program
	window.addEventListener('storage', function (e) {
		if (e.key === KEY && e.newValue) window.ApplyTheme(e.newValue);
	});
})();
