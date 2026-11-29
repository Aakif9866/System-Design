import Link from "next/link";

export default function NotFound() {
  return <p className="empty">Topic not found. <Link href="/">Go home</Link></p>;
}
