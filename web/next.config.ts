import type { NextConfig } from "next";

// Fully static site: every topic page is generated at build time from ../lld and ../hld.
// `npm run build` writes plain HTML/CSS/JS to ./out — host it anywhere.
const nextConfig: NextConfig = {
  output: "export",
  trailingSlash: true,
};

export default nextConfig;
