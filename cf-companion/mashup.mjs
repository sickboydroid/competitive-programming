#!/usr/bin/env node

import axios from "axios";
import inquirer from "inquirer";
import chalk from "chalk";
import crypto from "crypto";

function sleep(ms) {
  return new Promise(resolve => setTimeout(resolve, ms));
}

function parseProblemInput(str) {
  const map = {};
  const matches = str.match(/[a-g][0-9]+/gi);
  if (!matches) return map;
  for (const m of matches) {
    const letter = m[0];
    const count = parseInt(m.slice(1));
    map[letter.toUpperCase()] = count;
  }
  return map;
}

function getDivTagMap(divInput) {
  const map = {
    div1: "Div. 1",
    div2: "Div. 2",
    div3: "Div. 3",
    div4: "Div. 4",
  };
  return divInput.map(x => map[x.toLowerCase()]);
}

async function fetchContests() {
  const { data } = await axios.get("https://codeforces.com/api/contest.list");
  return data.result.filter(
    c => c.phase === "FINISHED" && c.name.includes("Div")
  );
}

async function fetchContestProblems(contestId) {
  const { data } = await axios.get(
    `https://codeforces.com/api/contest.standings?contestId=${contestId}&from=1&count=1`
  );
  return data.result.problems;
}

function pickRandom(array, n) {
  const shuffled = [...array].sort(() => 0.5 - Math.random());
  return shuffled.slice(0, n);
}

(async () => {
  console.clear();
  console.log(chalk.cyan.bold("🤖 Codeforces Mashup Generator"));

  const answers = await inquirer.prompt([
    {
      name: "divs",
      message:
        "Enter which divisions (div1, div2, div3, div4) separated by comma:",
      validate: input =>
        input.match(/div[1234]/gi) ? true : "Enter valid divs like: div2,div3",
    },
    {
      name: "problems",
      message: "Enter problems like d3e1f2:",
      validate: input =>
        input.match(/^[a-g][0-9]+/i) ? true : "Use format like d3e1f2",
    },
  ]);

  const divTags = getDivTagMap(answers.divs.split(",").map(s => s.trim()));
  const probMap = parseProblemInput(answers.problems);
  const totalNeeded = Math.max(...Object.values(probMap));

  console.log(chalk.yellow("Fetching contests..."));
  const contests = await fetchContests();
  const eligibleContests = contests.filter(c =>
    divTags.some(tag => c.name.includes(tag))
  );

  const selectedContests = pickRandom(eligibleContests, totalNeeded);
  const allProbs = [];

  for (const contest of selectedContests) {
    console.log(chalk.gray(`Checking contest ${contest.id}...`));
    try {
      const probs = await fetchContestProblems(contest.id);
      probs.forEach(p => (p.contestId = contest.id));
      allProbs.push(...probs);
    } catch (_) {}
    await sleep(500); // Rate limit friendly
  }

  const selectedProblems = [];
  const countMap = {};

  for (const prob of allProbs) {
    const letter = prob.index[0].toUpperCase();
    if (probMap[letter] && (countMap[letter] || 0) < probMap[letter]) {
      selectedProblems.push(prob);
      countMap[letter] = (countMap[letter] || 0) + 1;
    }
  }

  console.log(
    chalk.green(`\n✔️ Selected ${selectedProblems.length} problems.`)
  );

  if (selectedProblems.length === 0) {
    console.log(chalk.red("❌ Could not find any matching problems."));
    return;
  }

  console.log(
    chalk.green.bold(
      "\n📋 Paste the following into the Codeforces mashup field:\n"
    )
  );
  selectedProblems.forEach(p => {
    console.log(`${p.contestId}${p.index}`);
  });
  console.log("https://codeforces.com/mashup/new");
})();
