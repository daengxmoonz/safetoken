# Settings Page

<figure><img src="../.gitbook/assets/app-settings.jpg" alt="Figure 24. Settings page"><figcaption><p>Figure 24. Settings page</p></figcaption></figure>


Here you can change the PIN used to unlock the token generator and set the time used for TOTP synchronisation. Keeping the time correct makes sure the generated codes are always accurate.

## Time setting

You can set the time in two formats: **Unix timestamp** or **datetime**.

For example, to match the token's clock to the current time, open [epochconverter.com/clock](https://www.epochconverter.com/clock) or any site that shows the current Unix timestamp in **GMT+0**.

<figure><img src="../.gitbook/assets/app-epoch.jpg" alt="Figure 25. Real-time Unix timestamp website"><figcaption><p>Figure 25. Real-time Unix timestamp website</p></figcaption></figure>


Type that timestamp into the field so it matches the running time, then press **Set Time**.

<figure><img src="../.gitbook/assets/app-set-time.jpg" alt="Figure 26. Entering a timestamp to set the time"><figcaption><p>Figure 26. Entering a timestamp to set the time</p></figcaption></figure>


{% hint style="warning" %}
The timestamp must equal the current running timestamp at the moment you press **Set Time**, otherwise the clock will not be in sync.
{% endhint %}

## PIN setting

Enter your **old PIN**, then the **new PIN** and **confirm new PIN**, and press **Change PIN**.

<figure><img src="../.gitbook/assets/app-change-pin.jpg" alt="Figure 27. Changing the PIN"><figcaption><p>Figure 27. Changing the PIN</p></figcaption></figure>


A notification confirms that the PIN was changed.

<figure><img src="../.gitbook/assets/app-change-pin-ok.jpg" alt="Figure 28. PIN changed notification"><figcaption><p>Figure 28. PIN changed notification</p></figcaption></figure>

