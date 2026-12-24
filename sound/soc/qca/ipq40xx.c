/* Copyright (c) 2015, The Linux Foundation. All rights reserved.
 *
 * Permission to use, copy, modify, and/or distribute this software for any
 * purpose with or without fee is hereby granted, provided that the above
 * copyright notice and this permission notice appear in all copies.
 *
 * THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES
 * WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF
 * MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR
 * ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
 * WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN
 * ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF
 * OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
 *
 */

#include <linux/clk.h>
#include <linux/delay.h>
#include <linux/module.h>
#include <linux/gpio.h>
#include <linux/platform_device.h>
#include <linux/of_platform.h>
#if !defined(CONFIG_MAPAC1300V)
#include <linux/gpio.h>
#endif
#include <linux/slab.h>
#include <sound/core.h>
#include <sound/soc.h>
#include <sound/soc-dapm.h>
#include <sound/pcm.h>
#include <sound/jack.h>
#include <asm/io.h>
#include <linux/pinctrl/consumer.h>

#include "ipq40xx-adss.h"
#if defined(CONFIG_MAPAC1300V)
#include "../codecs/rt5640.h"

static int ipq40xx_rt5640_asoc_hw_params(struct snd_pcm_substream *substream,
					struct snd_pcm_hw_params *params)
{
	struct snd_soc_pcm_runtime *rtd = substream->private_data;
	struct snd_soc_dai *codec_dai = rtd->codec_dai;
	struct snd_soc_codec *codec = codec_dai->codec;
	struct snd_soc_card *card = codec->card;
	int err;

	err = snd_soc_dai_set_pll(codec_dai, 0, RT5640_PLL1_S_BCLK1, params_rate(params) * 64, params_rate(params) * 512);
	if (err < 0) {
		pr_err("codec_dai pll not set\n");
		return err;
	}

	err = snd_soc_dai_set_sysclk(codec_dai, RT5640_SCLK_S_PLL1, params_rate(params) * 256, SND_SOC_CLOCK_IN);
	if (err < 0) {
		pr_err("codec_dai clock not set\n");
		return err;
	}

	return 0;
}

static struct snd_soc_ops ipq40xx_rt5640_ops = {
	.hw_params = ipq40xx_rt5640_asoc_hw_params,
};

static const struct snd_soc_dapm_widget ipq40xx_rt5640_dapm_widgets[] = {
	SND_SOC_DAPM_HP("Headphones", NULL),
	SND_SOC_DAPM_SPK("Speakers", NULL),
	SND_SOC_DAPM_MIC("Mic Jack", NULL),
};

static const struct snd_soc_dapm_route ipq40xx_rt5640_dapm_routes[] = {
	{"Headphones", NULL, "HPOR"},
	{"Headphones", NULL, "HPOL"},
	{"Speakers", NULL, "SPOLP"},
	{"Speakers", NULL, "SPOLN"},
};

static const struct snd_kcontrol_new ipq40xx_rt5640_controls[] = {
	SOC_DAPM_PIN_SWITCH("Speakers"),
	SOC_DAPM_PIN_SWITCH("Headphones"),
};
#endif

static struct snd_soc_dai_link ipq40xx_snd_dai[] = {
	/* Front end DAI Links */
#if defined(CONFIG_MAPAC1300V)
	{
		.name		= "IPQ40xx Media1",
		.stream_name	= "I2S",
		/* Front End DAI Name */
		.cpu_dai_name	= "qca-i2s-dai",
		/* Platform Driver Name */
		.platform_name	= "7709000.qca-pcm-i2s",
		/* Codec DAI Name */
		.codec_dai_name	= "rt5640-aif1",
		/*Codec Driver Name */
		.codec_name	= "rt5640.0-001c",
		.ops = &ipq40xx_rt5640_ops,
		.dai_fmt = SND_SOC_DAIFMT_I2S | SND_SOC_DAIFMT_NB_NF | SND_SOC_DAIFMT_CBS_CFS,
	},
#else
	{
		.name		= "IPQ40xx Media1",
		.stream_name	= "I2S",
		/* Front End DAI Name */
		.cpu_dai_name	= "qca-i2s-dai",
		/* Platform Driver Name */
		.platform_name	= "7709000.qca-pcm-i2s",
		/* Codec DAI Name */
		.codec_dai_name	= "qca-i2s-codec-dai",
		/*Codec Driver Name */
		.codec_name	= "qca_codec.0-0012",
	},
	{
		.name		= "IPQ40xx Media2",
		.stream_name	= "TDM",
		.cpu_dai_name	= "qca-tdm-dai",
		.platform_name	= "7709000.qca-pcm-tdm",
		.codec_dai_name	= "qca-tdm-codec-dai",
		.codec_name	= "qca_codec.0-0012",
	},
	{
		.name		= "IPQ40xx Media3",
		.stream_name	= "I2S1",
		.cpu_dai_name	= "qca-i2s1-dai",
		.platform_name	= "770b000.qca-pcm-i2s1",
		.codec_dai_name	= "qca-i2s1-codec-dai",
		.codec_name	= "qca_codec.0-0012",
	},
	{
		.name		= "IPQ40xx Media4",
		.stream_name	= "I2S2",
		.cpu_dai_name	= "qca-i2s2-dai",
		.platform_name	= "770d000.qca-pcm-i2s2",
		.codec_dai_name	= "qca-i2s2-codec-dai",
		.codec_name	= "qca_codec.0-0012",
	},
	{
		.name           = "IPQ40xx Media5",
		.stream_name    = "SPDIF",
		.cpu_dai_name   = "qca-spdif-dai",
		.platform_name  = "7707000.qca-pcm-spdif",
		.codec_dai_name = "qca-spdif-codec-dai",
		.codec_name	= "qca_codec.0-0012",
	},
#endif
};

static struct snd_soc_card snd_soc_card_qca = {
	.name		= "ipq40xx_snd_card",
	.dai_link	= ipq40xx_snd_dai,
	.num_links	= ARRAY_SIZE(ipq40xx_snd_dai),
#if defined(CONFIG_MAPAC1300V)
	.dapm_widgets = ipq40xx_rt5640_dapm_widgets,
	.num_dapm_widgets = ARRAY_SIZE(ipq40xx_rt5640_dapm_widgets),
	.dapm_routes = ipq40xx_rt5640_dapm_routes,
	.num_dapm_routes = ARRAY_SIZE(ipq40xx_rt5640_dapm_routes),
	.controls	= ipq40xx_rt5640_controls,
	.num_controls = ARRAY_SIZE(ipq40xx_rt5640_controls),
	.fully_routed = true,
#endif
};

static const struct of_device_id ipq40xx_audio_id_table[] = {
	{ .compatible = "qca,ipq40xx-audio" },
	{},
};
MODULE_DEVICE_TABLE(of, ipq40xx_audio_id_table);

static int ipq40xx_audio_probe(struct platform_device *pdev)
{
	int ret;
	struct snd_soc_card *card = &snd_soc_card_qca;
#if !defined(CONFIG_MAPAC1300V)
	struct dev_pin_info *pins;
	struct pinctrl_state *pin_state;

	card->dev = &pdev->dev;
	pins = card->dev->pins;
/*
 * If the sound card registration fails, then the audio TLMM change
 * is also reverted. Due to this, the pins are seen to toggle causing
 * pop noise. To avoid this, the pins are set to GPIO state and moved
 * to audio functionality only when the sound card registration is
 * successful.
 */
	pin_state = pinctrl_lookup_state(pins->p, "audio");
	if (IS_ERR(pin_state)) {
		pr_err("audio pinctrl state not available\n");
		return PTR_ERR(pin_state);
	}

	ret = devm_snd_soc_register_card(&pdev->dev, card);
	if (ret) {
		pr_err("\nsnd_soc_register_card() failed:%d\n", ret);
		return ret;
	}

	ipq40xx_audio_adss_init();

	pinctrl_select_state(pins->p, pin_state);
#else
	card->dev = &pdev->dev;
	
	ret = devm_snd_soc_register_card(&pdev->dev, card);
	if (ret) {
		pr_err("\nsnd_soc_register_card() failed:%d\n", ret);
		return ret;
	}

	ipq40xx_audio_adss_init();
#endif

	return ret;
}

#if !defined(CONFIG_MAPAC1300V)
static int ipq40xx_audio_remove(struct platform_device *pdev)
{
	struct snd_soc_card *card = platform_get_drvdata(pdev);

	snd_soc_unregister_card(card);
	card->dev = NULL;

	return 0;
}
#endif

static struct platform_driver ipq40xx_audio_driver = {
	.driver = {
		.name = "ipq40xx_audio",
		.owner = THIS_MODULE,
#if defined(CONFIG_MAPAC1300V)
		.pm = &snd_soc_pm_ops,
#endif
		.of_match_table = ipq40xx_audio_id_table,
	},
	.probe = ipq40xx_audio_probe,
#if !defined(CONFIG_MAPAC1300V)
	.remove = ipq40xx_audio_remove,
#endif
};

module_platform_driver(ipq40xx_audio_driver);

MODULE_ALIAS("platform:ipq40xx_audio");
MODULE_LICENSE("Dual BSD/GPL");
MODULE_DESCRIPTION("ALSA SoC IPQ40xx Machine Driver");
