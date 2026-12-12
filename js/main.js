/* ==========================================================================
   26ECSC202 — Design and Analysis of Algorithms Portfolio
   Vanilla JavaScript: Navigation, Scroll-Spy, View Switcher, Copy Code, KaTeX
   ========================================================================== */

document.addEventListener('DOMContentLoaded', () => {
  initMobileNav();
  initDropdown();
  initCopyButtons();
  initViewSwitcher();
  initScrollSpy();
  initKaTeX();
});

function initMobileNav() {
  const toggleBtn = document.getElementById('mobile-nav-btn');
  const nav = document.getElementById('header-nav');
  if (!toggleBtn || !nav) return;

  toggleBtn.addEventListener('click', () => {
    const isOpen = nav.classList.toggle('mobile-open');
    toggleBtn.setAttribute('aria-expanded', String(isOpen));
  });

  document.addEventListener('keydown', (e) => {
    if (e.key === 'Escape' && nav.classList.contains('mobile-open')) {
      nav.classList.remove('mobile-open');
      toggleBtn.setAttribute('aria-expanded', 'false');
    }
  });
}

function initDropdown() {
  const dropdown = document.getElementById('topics-dropdown');
  const btn = document.getElementById('topics-dropdown-btn');
  if (!dropdown || !btn) return;

  btn.addEventListener('click', (e) => {
    e.stopPropagation();
    const isOpen = dropdown.classList.toggle('open');
    btn.setAttribute('aria-expanded', String(isOpen));
  });

  document.addEventListener('click', (e) => {
    if (!dropdown.contains(e.target)) {
      dropdown.classList.remove('open');
      btn.setAttribute('aria-expanded', 'false');
    }
  });

  document.addEventListener('keydown', (e) => {
    if (e.key === 'Escape') {
      dropdown.classList.remove('open');
      btn.setAttribute('aria-expanded', 'false');
    }
  });
}

function initCopyButtons() {
  const buttons = document.querySelectorAll('.copy-btn');
  buttons.forEach((btn) => {
    btn.addEventListener('click', async () => {
      const card = btn.closest('.code-card');
      const codeEl = card ? card.querySelector('pre code') : null;
      if (!codeEl) return;

      const text = codeEl.innerText;
      try {
        await navigator.clipboard.writeText(text);
        showCopiedState(btn);
      } catch {
        // Fallback for non-HTTPS local file previews
        const textarea = document.createElement('textarea');
        textarea.value = text;
        textarea.style.position = 'fixed';
        textarea.style.opacity = '0';
        document.body.appendChild(textarea);
        textarea.select();
        document.execCommand('copy');
        document.body.removeChild(textarea);
        showCopiedState(btn);
      }
    });
  });
}

function showCopiedState(btn) {
  const original = btn.textContent;
  btn.textContent = 'Copied!';
  btn.classList.add('copied');
  window.setTimeout(() => {
    btn.textContent = original;
    btn.classList.remove('copied');
  }, 1800);
}

function initViewSwitcher() {
  const buttons = document.querySelectorAll('[data-view-btn]');
  if (!buttons.length) return;

  const theoryEls = document.querySelectorAll('[data-part="theory"]');
  const labEls = document.querySelectorAll('[data-part="lab"]');

  buttons.forEach((btn) => {
    btn.addEventListener('click', () => {
      const mode = btn.getAttribute('data-view-btn');

      buttons.forEach((b) => {
        const active = b === btn;
        b.classList.toggle('active', active);
        b.setAttribute('aria-pressed', String(active));
      });

      theoryEls.forEach((el) => {
        el.classList.toggle('is-hidden', mode === 'lab');
      });

      labEls.forEach((el) => {
        el.classList.toggle('is-hidden', mode === 'theory');
      });
    });
  });
}

function initScrollSpy() {
  const tocLinks = document.querySelectorAll('.toc-link');
  if (!tocLinks.length) return;

  const sections = [];
  tocLinks.forEach((link) => {
    const href = link.getAttribute('href');
    if (href && href.startsWith('#')) {
      const target = document.getElementById(href.slice(1));
      if (target) sections.push({ id: href.slice(1), el: target });
    }
  });

  if (!sections.length) return;

  const setActive = (activeId) => {
    tocLinks.forEach((link) => {
      const matches = link.getAttribute('href') === `#${activeId}`;
      link.classList.toggle('active', matches);
    });
  };

  const onScroll = () => {
    const offset = 150;
    let currentId = sections[0].id;

    for (const item of sections) {
      if (item.el.classList.contains('is-hidden')) continue;
      const rect = item.el.getBoundingClientRect();
      if (rect.top <= offset) {
        currentId = item.id;
      }
    }
    setActive(currentId);
  };

  window.addEventListener('scroll', onScroll, { passive: true });
  onScroll();
}

function initKaTeX() {
  if (typeof renderMathInElement === 'function') {
    renderMathInElement(document.body, {
      delimiters: [
        { left: '$$', right: '$$', display: true },
        { left: '\\[', right: '\\]', display: true },
        { left: '$', right: '$', display: false },
        { left: '\\(', right: '\\)', display: false }
      ],
      throwOnError: false
    });
  }
}
