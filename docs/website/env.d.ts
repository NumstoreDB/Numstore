/// <reference types="vite/client" />

declare module '*.vue' {
  import type { DefineComponent } from 'vue'
  const component: DefineComponent<{}, {}, any>
  export default component
}

// Made by plugins/content.ts from the Markdown in docs/.
declare module 'virtual:content' {
  import type { Component } from 'vue'

  export interface Page {
    file: string // relative to docs/, e.g. 'query-language.md'
    path: string // site route
    title: string // the first level 1 heading
    load: () => Promise<{ default: Component }>
  }

  export const docs: Page[]
}

interface ImportMetaEnv {
  readonly VITE_YOUTUBE_API_KEY?: string
}

interface ImportMeta {
  readonly env: ImportMetaEnv
}
