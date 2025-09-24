# Spotify Auth Callback Helper

This static site captures the authorization code returned by Spotify's OAuth flow so you can manually exchange it for tokens while developing a script or CLI integration.

## 1. Enable GitHub Pages
1. Push this directory to a new GitHub repository (for example, `spotify-auth-callback`).
2. In the repository settings, open **Pages**.
3. Under **Build and deployment**, choose **Deploy from a branch**.
4. Select the `main` branch and set the folder to `/docs`.
5. Save. GitHub Pages will publish your site at `https://<USERNAME>.github.io/<REPOSITORY>/`.

## 2. Configure the Spotify App Redirect URI
In the [Spotify Developer Dashboard](https://developer.spotify.com/dashboard/):

1. Open your application settings.
2. Under **Redirect URIs**, add:
   ```text
   https://<USERNAME>.github.io/<REPOSITORY>/spotify/callback
   ```
3. Save the settings.

## 3. Capture the Code
1. Start the Spotify authorization flow from your local script, pointing the redirect URI to the URL above.
2. After approving access, Spotify will redirect to the callback page and show the `code` and `state` query parameters.
3. Click **Copy code** to copy the authorization code to your clipboard.

## 4. Exchange the Code for Tokens with Python & Spotipy
```python
import spotipy
from spotipy.oauth2 import SpotifyOAuth

sp_oauth = SpotifyOAuth(
    client_id="YOUR_CLIENT_ID",
    client_secret="YOUR_CLIENT_SECRET",
    redirect_uri="https://<USERNAME>.github.io/<REPOSITORY>/spotify/callback",
    scope="user-read-private user-read-email",  # adjust scopes as needed
)

auth_response = input("Paste the full redirect URL here: ")
code = sp_oauth.parse_response_code(auth_response)

# Fetch access and refresh tokens
if code:
    token_info = sp_oauth.get_access_token(code)
    access_token = token_info["access_token"]
    refresh_token = token_info.get("refresh_token")
    print("Access token:", access_token)
    print("Refresh token:", refresh_token)
else:
    raise RuntimeError("No authorization code found in the redirect URL.")
```

Keep your client secret private. Regenerate the secret in the Spotify dashboard if you accidentally expose it.
