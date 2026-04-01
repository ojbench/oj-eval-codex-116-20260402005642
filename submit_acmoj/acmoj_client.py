#!/usr/bin/env python3
# -*- coding: utf-8 -*-
import requests, json, argparse, os
from typing import Optional, Dict, Any
from datetime import datetime

class ACMOJClient:
    def __init__(self, access_token: str):
        self.api_base = "https://acm.sjtu.edu.cn/OnlineJudge/api/v1"
        self.headers = {
            "Authorization": f"Bearer {access_token}",
            "Content-Type": "application/x-www-form-urlencoded",
            "User-Agent": "ACMOJ-Python-Client/2.2"
        }
        self.submission_log_file = "/workspace/submission_ids.log"

    def _make_request(self, method: str, endpoint: str, data: Dict[str, Any] = None, params: Dict[str, Any] = None) -> Optional[Dict]:
        url = f"{self.api_base}{endpoint}"
        try:
            if method.upper() == "GET":
                r = requests.get(url, headers=self.headers, params=params, timeout=10, proxies={"https": None, "http": None})
            elif method.upper() == "POST":
                r = requests.post(url, headers=self.headers, data=data, timeout=10, proxies={"https": None, "http": None})
            else:
                print("Unsupported HTTP method")
                return None
            if r.status_code == 204:
                return {"status": "success", "message": "Operation successful"}
            r.raise_for_status()
            return r.json() if r.content else {"status": "success"}
        except requests.exceptions.RequestException as e:
            print(f"API Request failed: {e}")
            try:
                print(f"Response text: {r.text}")
            except Exception:
                pass
            return None

    def _save_submission_id(self, submission_id: int) -> None:
        try:
            timestamp = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
            with open(self.submission_log_file, 'a') as f:
                f.write(json.dumps({"timestamp": timestamp, "submission_id": submission_id}) + "\n")
            print(f"✅ Submission ID {submission_id} saved to {self.submission_log_file}")
        except Exception as e:
            print(f"⚠️ Warning: Failed to save submission ID: {e}")

    def submit_code(self, problem_id: int, language: str, code_text: str) -> Optional[Dict]:
        data = {"language": language, "code": code_text}
        res = self._make_request("POST", f"/problem/{problem_id}/submit", data=data)
        if res and "id" in res:
            self._save_submission_id(res["id"])
        return res

    def get_submission_detail(self, submission_id: int) -> Optional[Dict]:
        return self._make_request("GET", f"/submission/{submission_id}")

    def abort_submission(self, submission_id: int) -> Optional[Dict]:
        return self._make_request("POST", f"/submission/{submission_id}/abort")


def main():
    p = argparse.ArgumentParser(description="ACMOJ API Command Line Client")
    p.add_argument("--token", default=os.environ.get("ACMOJ_TOKEN"))
    sub = p.add_subparsers(dest="command", required=True)

    s = sub.add_parser("submit", help="Submit a source file")
    s.add_argument("--problem-id", type=int, required=True)
    s.add_argument("--language", type=str, required=True)
    s.add_argument("--code-file", type=str, required=True)

    st = sub.add_parser("status", help="Check submission status")
    st.add_argument("--submission-id", type=int, required=True)

    ab = sub.add_parser("abort", help="Abort submission evaluation")
    ab.add_argument("--submission-id", type=int, required=True)

    args = p.parse_args()
    if not args.token:
        print("Error: Access token not provided. Use --token or set ACMOJ_TOKEN")
        return
    client = ACMOJClient(args.token)

    if args.command == "submit":
        try:
            with open(args.code_file, 'r', encoding='utf-8') as f:
                code_text = f.read()
        except FileNotFoundError:
            print(f"Error: Code file not found at {args.code_file}")
            return
        except Exception as e:
            print(f"Error: Failed to read code file: {e}")
            return
        res = client.submit_code(args.problem_id, args.language, code_text)
    elif args.command == "status":
        res = client.get_submission_detail(args.submission_id)
    elif args.command == "abort":
        res = client.abort_submission(args.submission_id)
    else:
        res = None

    if res:
        print(json.dumps(res))
    else:
        exit(1)

if __name__ == "__main__":
    main()
