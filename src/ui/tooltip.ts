// Tooltip for the HUD items under the mouse. The browser's own tooltip (the title
// attribute) appears only after a delay that a page cannot change, so this one is a
// plain element that follows the mouse and shows at once.

/** Gap between the mouse pointer and the tooltip, in CSS pixels. */
const OFFSET_X = 12;
const OFFSET_Y = 20;
/** Smallest distance kept from the window edges. */
const MARGIN = 4;

export class Tooltip {
  private readonly el: HTMLDivElement;
  private text = '';
  private x = NaN;
  private y = NaN;

  constructor() {
    const el = document.createElement('div');
    el.setAttribute('role', 'tooltip');
    Object.assign(el.style, {
      position: 'fixed',
      left: '0',
      top: '0',
      zIndex: '10',
      display: 'none',
      pointerEvents: 'none',
      padding: '3px 7px',
      background: 'rgba(0, 0, 0, 0.85)',
      border: '1px solid #3f3',
      borderRadius: '3px',
      color: '#3f3',
      font: '13px/1.4 sans-serif',
      whiteSpace: 'nowrap',
    } satisfies Partial<CSSStyleDeclaration>);
    document.body.appendChild(el);
    this.el = el;
  }

  /** Show `text` next to the mouse at (clientX, clientY); '' hides the tooltip. */
  update(text: string, clientX: number, clientY: number): void {
    if (text !== this.text) {
      this.text = text;
      this.el.textContent = text;
      this.el.style.display = text ? 'block' : 'none';
      this.x = NaN; // place it again: its size changed
    }
    if (!text || (clientX === this.x && clientY === this.y)) return;
    this.x = clientX;
    this.y = clientY;
    // Below right of the pointer; to the left or above where it would leave the window.
    const w = this.el.offsetWidth;
    const h = this.el.offsetHeight;
    let left = clientX + OFFSET_X;
    if (left + w > innerWidth - MARGIN) left = clientX - OFFSET_X - w;
    let top = clientY + OFFSET_Y;
    if (top + h > innerHeight - MARGIN) top = clientY - OFFSET_Y - h;
    left = Math.max(MARGIN, left);
    top = Math.max(MARGIN, top);
    this.el.style.transform = `translate(${Math.round(left)}px, ${Math.round(top)}px)`;
  }
}
