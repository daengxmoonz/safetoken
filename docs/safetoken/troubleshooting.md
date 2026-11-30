# Troubleshooting

<details>

<summary>The token generator does not turn on</summary>

The device is probably not getting power. Check the battery or the USB cable.

</details>

<details>

<summary>The TOTP code is not accepted</summary>

Make sure the token's clock matches the current Unix timestamp (GMT+0). You can see the timestamp on the Generate Code page, and fix it on the [Settings Page](desktop-application-guide/settings-page.md).

If the code is still rejected, check that the secret key you registered is correct.

</details>

<details>

<summary>The desktop application cannot connect to the token generator</summary>

Make sure the token is connected to the PC/laptop through the Mini USB (USB TTL) port, and check in Device Manager that it is detected as a USB Serial Port.

</details>
