# Google

Google provides many online services, including Search, Gmail, Google Drive, Google Maps, Google Photos, and Android. Follow these steps to turn on Google 2-Step Verification with SafeToken.

## Step 1. Turn on 2FA

1. Sign in to your Google account, click your profile picture, and choose **Manage your Google Account**.

<figure><img src="../.gitbook/assets/google-1.jpg" alt="Manage your Google Account"><figcaption><p>Manage your Google Account</p></figcaption></figure>


2. Open the **Security** tab and click **2-Step Verification**.

<figure><img src="../.gitbook/assets/google-2.jpg" alt="Security tab"><figcaption><p>Security tab</p></figcaption></figure>


3. Click **Turn on 2-Step Verification**.

<figure><img src="../.gitbook/assets/google-3.png" alt="Turn on 2-Step Verification"><figcaption><p>Turn on 2-Step Verification</p></figcaption></figure>


4. Go to **Authenticator** and click **Add authenticator app**.

<figure><img src="../.gitbook/assets/google-4.png" alt="Authenticator option"><figcaption><p>Authenticator option</p></figcaption></figure>


5. Click **Set up authenticator**.

<figure><img src="../.gitbook/assets/google-5.png" alt="Set up authenticator"><figcaption><p>Set up authenticator</p></figcaption></figure>


6. Google shows your setup key.

<figure><img src="../.gitbook/assets/google-6.png" alt="Setup key (hidden here)"><figcaption><p>Setup key (hidden here)</p></figcaption></figure>


## Step 2. Set up the token generator

Register the QR code or secret key in the token generator through the desktop application (see [Add Account Page](../desktop-application-guide/add-account-page.md)).

## Step 3. Verify the code

Restart the token generator, generate the code for the account, enter it, and click **Verify**.

<figure><img src="../.gitbook/assets/google-verify.png" alt="Entering the code"><figcaption><p>Entering the code</p></figcaption></figure>


When verification succeeds, Google confirms that the authenticator was added. From now on Google will ask for a code from your token every time you sign in.

<figure><img src="../.gitbook/assets/google-done.png" alt="Authenticator added"><figcaption><p>Authenticator added</p></figcaption></figure>

