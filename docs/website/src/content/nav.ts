// How the docs are grouped on the site. This is the one place that orders
// pages; it does not have to follow the folders in docs/.

import { docs, type Page } from 'virtual:content'

export interface Group {
  title?: string
  pages: Page[]
}

export interface Tab {
  label: string
  path: string // the first page of the tab
  groups: Group[]
}

const layout: { label: string; groups: { title?: string; files: string[] }[] }[] = [
  {
    label: 'Docs',
    groups: [
      {
        files: [
          'why-numstore.md',
          'query-language.md',
          'types.md',
          'transactions-and-concurrency.md',
        ],
      },
      {
        title: 'Project',
        files: ['ai-usage-policy.md'],
      },
    ],
  },
]

const byFile = new Map(docs.map((p) => [p.file, p]))

function pageFor(file: string): Page {
  const page = byFile.get(file)
  if (!page) throw new Error(`nav.ts lists docs/${file}, but that file does not exist`)
  return page
}

export const tabs: Tab[] = layout.map(({ label, groups }) => {
  const resolved = groups.map((g) => ({ title: g.title, pages: g.files.map(pageFor) }))
  return { label, path: resolved[0].pages[0].path, groups: resolved }
})

// Where "Read the docs" buttons go.
export const startPath = pageFor('why-numstore.md').path

const listed = new Set(tabs.flatMap((t) => t.groups.flatMap((g) => g.pages)))
const unlisted = docs.filter((p) => !listed.has(p))
if (import.meta.env.DEV && unlisted.length > 0) {
  console.warn(
    'These docs are not in nav.ts:',
    unlisted.map((p) => p.file),
  )
}

// Unlisted pages still get a route. They show the first tab's sidebar.
export function tabFor(page: Page): Tab {
  return tabs.find((t) => t.groups.some((g) => g.pages.includes(page))) ?? tabs[0]
}

// The pages before and after this one, in tab order.
export function neighbours(page: Page): { prev?: Page; next?: Page } {
  const pages = tabFor(page).groups.flatMap((g) => g.pages)
  const i = pages.indexOf(page)
  if (i < 0) return {}
  return { prev: pages[i - 1], next: pages[i + 1] }
}
