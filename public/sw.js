// Service worker for the installed app (PWA): lets the game start offline.
// Pages: network first, so a new deploy is picked up at once; cached copy when offline.
// Other files: answered from the cache and refreshed in the background (the built
// scripts have content hashes in their names, so a new deploy fetches new ones).

const CACHE = 'neu-hetzer-v1';

self.addEventListener('install', () => self.skipWaiting());
self.addEventListener('activate', (e) => e.waitUntil(self.clients.claim()));

async function store(req, res) {
  if (!res.ok) return;
  const cache = await caches.open(CACHE);
  await cache.put(req, res);
}

self.addEventListener('fetch', (e) => {
  const req = e.request;
  const url = new URL(req.url);
  if (req.method !== 'GET' || url.origin !== self.location.origin) return;
  // The WORLD HI-SCORE API (/api/scores) always goes to the network.
  if (url.pathname.includes('/api/')) return;

  if (req.mode === 'navigate') {
    e.respondWith(
      fetch(req)
        .then((res) => {
          e.waitUntil(store(req, res.clone()));
          return res;
        })
        .catch(async () => (await caches.match(req, { ignoreSearch: true })) ?? Response.error()),
    );
    return;
  }

  e.respondWith(
    caches.match(req).then((hit) => {
      const net = fetch(req).then((res) => {
        e.waitUntil(store(req, res.clone()));
        return res;
      });
      if (hit) {
        e.waitUntil(net.catch(() => {}));
        return hit;
      }
      return net;
    }),
  );
});
