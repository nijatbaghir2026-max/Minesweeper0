from http.server import BaseHTTPRequestHandler, HTTPServer
from urllib.parse import urlparse, parse_qs
import subprocess

class RequestHandler(BaseHTTPRequestHandler):
    def do_GET(self):
        parsed_url = urlparse(self.path)
        if parsed_url.path == "/":
            self.send_response(200)
            self.send_header("Content-type", "text/html; charset=utf-8")
            self.end_headers()
            with open("index.html", "rb") as f:
                self.wfile.write(f.read())
        
        elif parsed_url.path == "/calculate":
            params = parse_qs(parsed_url.query)
            total_cells = params.get("total_cells", [""])[0]
            mines = params.get("mines", [""])[0]
            clicks = params.get("clicks", [""])[0]
            reshuffle = params.get("reshuffle", [""])[0]
            result = subprocess.run(
                ["docker", "run", "--rm", "minesweeper-app", total_cells, mines, clicks, reshuffle],
                capture_output=True,
                text=True
            )

            if result.returncode == 0:
                self.send_response(200)
                output = f"<pre>{result.stdout}</pre>"
            else:
                self.send_response(400)
                output = f"<p style='color:red;'>Error: {result.stderr}</p>"
                
            self.send_header("Content-type", "text/html; charset=utf-8")
            self.end_headers()
            html = f"""
            <!DOCTYPE html>
            <html>
            <body>
                <h2>Calculation Result</h2>
                {output}
                <a href="/">Calculate Again</a>
            </body>
            </html>
            """
            self.wfile.write(html.encode("utf-8"))


        else:
            self.send_response(404)
            self.end_headers()    


if __name__=="__main__":
    server = HTTPServer(("0.0.0.0", 8000), RequestHandler)
    print("Server running on http://localhost:8000")
    server.serve_forever()