// Maps a Markdown file under docs/ to its URL on the site. The build plugin
// (link rewriting) and the router both use it, so links and routes agree.

// The docs home: /docs shows this page.
export const HOME_FILE = 'why-numstore.md'

export function routeFor(file: string): string {
  if (file === HOME_FILE) return '/docs'

  // query-language.md -> /docs/query-language
  const slug = file.replace(/\.md$/, '').toLowerCase().replace(/_/g, '-')
  return `/docs/${slug}`
}
